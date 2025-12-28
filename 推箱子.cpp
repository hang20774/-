#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<conio.h>
#include<stdlib.h> 
#include<time.h> 

// 游戏元素定义
#define WALL 1
#define EMPTY 0
#define BOX 4
#define TARGET 3
#define PLAYER 6
#define BOX_ON_TARGET 7
#define PLAYER_ON_TARGET 9

// 全局变量
int Map[4][8][8]; // （0:第1关、1:第2关、2:第3关、3:随机关卡）
int g_level = 0;
int g_boxnum[] = { 4,3,2,0 }; // 新增第3关箱子数为2，随机关卡箱子数动态生成
int g_totalFixedLevels = 3; // 固定关卡数扩展为3个

// 绘制游戏地图
void drapmap(int Map[][8][8]) {
	for (int i = 0; i < 8; i++)
	{
		for (int j = 0; j < 8; j++)
		{
			switch (Map[g_level][i][j])
			{
			case EMPTY:printf("  "); break;//空地
			case WALL:printf(" ■"); break;//墙壁
			case TARGET:printf(" ☆"); break;//目的地
			case BOX:printf(" □"); break;//箱子
			case PLAYER:printf(" ♀"); break;//人物
			case BOX_ON_TARGET:printf(" ?"); break;//箱子在目的地
			case PLAYER_ON_TARGET:printf(" ♀"); break;//人在目的地
			}
		}
		printf("\n");
	}
}

// 辅助函数：深度优先搜索(DFS)判断区域是否连通（防止墙壁封闭）
void dfs(int x, int y, int visited[8][8], int tempMap[8][8]) {
    // 越界、墙壁、已访问则返回
    if (x < 1 || x > 6 || y < 1 || y > 6 || tempMap[x][y] == WALL || visited[x][y] == 1) {
        return;
    }
    visited[x][y] = 1; // 标记为已访问
    // 上下左右递归搜索
    dfs(x-1, y, visited, tempMap);
    dfs(x+1, y, visited, tempMap);
    dfs(x, y-1, visited, tempMap);
    dfs(x, y+1, visited, tempMap);
}

// 辅助函数：判断当前地图内部是否连通（无封闭区域）
int isMapConnected(int tempMap[8][8]) {
    int visited[8][8] = {0};
    int startX = -1, startY = -1;

    // 找到第一个内部非墙壁位置作为起点
    for (int i = 1; i <= 6; i++) {
        for (int j = 1; j <= 6; j++) {
            if (tempMap[i][j] != WALL) {
                startX = i;
                startY = j;
                break;
            }
        }
        if (startX != -1) break;
    }

    // 若没有非墙壁位置（理论上不可能，防止异常）
    if (startX == -1) return 0;

    // DFS遍历所有连通区域
    dfs(startX, startY, visited, tempMap);

    // 检查所有内部非墙壁位置是否都被访问到（连通）
    for (int i = 1; i <= 6; i++) {
        for (int j = 1; j <= 6; j++) {
            if (tempMap[i][j] != WALL && visited[i][j] == 0) {
                return 0; // 存在未连通区域（封闭）
            }
        }
    }
    return 1; // 地图连通，无封闭区域
}

// 修改后的随机关卡生成函数（周围墙壁+内部非封闭墙壁）
void generateRandomLevel() {
	// 1. 初始化随机关卡地图为全空地
	for (int i = 0; i < 8; i++) {
		for (int j = 0; j < 8; j++) {
			Map[3][i][j] = EMPTY;
		}
	}

	// 2. 生成周围一圈墙壁（固定边缘墙壁）
	// 上下边缘（i=0 上边缘，i=7 下边缘，所有j都设为墙壁）
	for (int j = 0; j < 8; j++) {
		Map[3][0][j] = WALL;   // 上边缘墙壁
		Map[3][7][j] = WALL;   // 下边缘墙壁
	}
	// 左右边缘（j=0 左边缘，j=7 右边缘，所有i都设为墙壁）
	for (int i = 0; i < 8; i++) {
		Map[3][i][0] = WALL;   // 左边缘墙壁
		Map[3][i][7] = WALL;   // 右边缘墙壁
	}

    // 3. 生成内部墙壁（i=1~6, j=1~6），确保不形成封闭区域
    int tempMap[8][8]; // 临时地图，用于判断连通性
    int wallCount = rand() % 6 + 3; // 内部墙壁数量：3~8个（数量适中，不拥挤）

    // 复制原始地图（周围墙壁+内部空地）到临时地图
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            tempMap[i][j] = Map[3][i][j];
        }
    }

    // 循环生成内部墙壁，直到满足数量且无封闭区域
    int generatedWall = 0;
    while (generatedWall < wallCount) {
        // 随机选择内部位置（i=1~6, j=1~6，非边缘）
        int x = rand() % 6 + 1;
        int y = rand() % 6 + 1;

        // 该位置已为墙壁，跳过
        if (tempMap[x][y] == WALL) {
            continue;
        }

        // 尝试放置墙壁
        tempMap[x][y] = WALL;

        // 判断放置后是否形成封闭区域
        if (isMapConnected(tempMap)) {
            // 无封闭区域，正式放置到真实地图
            Map[3][x][y] = WALL;
            generatedWall++;
        } else {
            // 形成封闭区域，撤销本次墙壁放置
            tempMap[x][y] = EMPTY;
        }
    }

	// 4. 随机生成箱子和目的地（数量一致，2-4个，且不生成在靠墙/墙壁位置）
	int boxCount = rand() % 3 + 2; // 2-4个箱子/目的地
	g_boxnum[3] = boxCount;
	// 生成目的地（不靠墙+非墙壁：i∈[2,5]，j∈[2,5]，避免与墙壁重叠）
	int targetCount = 0;
	while (targetCount < boxCount) {
		int x = rand() % 4 + 2; // 2~5，完全不靠墙
		int y = rand() % 4 + 2;
		if (Map[3][x][y] == EMPTY) {
			Map[3][x][y] = TARGET;
			targetCount++;
		}
	}
	// 生成箱子（不靠墙+非墙壁：i∈[2,5]，j∈[2,5]，不与目的地/墙壁重叠）
	int boxGenCount = 0;
	while (boxGenCount < boxCount) {
		int x = rand() % 4 + 2; // 2~5，完全不靠墙
		int y = rand() % 4 + 2;
		if (Map[3][x][y] == EMPTY) {
			Map[3][x][y] = BOX;
			boxGenCount++;
		}
	}

	// 5. 随机生成角色（在可移动区域，不靠墙+非墙壁）
	while (1) {
		int x = rand() % 4 + 2; // 2~5，完全不靠墙
		int y = rand() % 4 + 2;
		if (Map[3][x][y] == EMPTY) {
			Map[3][x][y] = PLAYER;
			break;
		}
	}

	printf("随机关卡生成成功！箱子数量：%d，内部墙壁数量：%d\n", boxCount, wallCount);
}

// 关卡选择菜单函数（扩展为4个选项）
void selectLevel() {
	int select = 0;
	while (1) {
		system("cls");
		// 打印关卡选择界面（新增第3固定关卡，总选项4个）
		printf("==================== 推箱子关卡选择 ====================\n");
		printf("                     1. 第1关（固定）\n");
		printf("                     2. 第2关（固定）\n");
		printf("                     3. 第3关（固定）\n");
		printf("                     4. 随机关卡\n");
		printf("=======================================================\n");
		printf("请输入关卡编号（1/2/3/4），按Q/q退出游戏\n");

		// Q/q退出
		select = getch();
		if (select == 'q' || select == 'Q') {
			printf("正在退出游戏...\n");
			exit(0);
		}

		select = select - '0';
		// 验证选择有效性（扩展为1-4）
		if (select >= 1 && select <= 4) {
			if (select == 4) {
				// 选择随机关卡，先生成再切换
				srand((unsigned int)time(NULL)); // 初始化随机数种子
				generateRandomLevel();
				g_level = 3; // 切换到随机关卡（索引3）
				printf("已进入随机关卡，按任意键开始游戏...\n");
			} else {
				g_level = select - 1; // 固定关卡索引0/1/2（对应1/2/3关）
				printf("已选择第%d关，按任意键进入游戏...\n", select);
			}
			getch();
			break;
		} else {
			printf("输入无效！请选择1/2/3/4，按任意键重新选择...\n");
			getch();
		}
	}
}

int main()
{
	// 初始化3个固定关卡地图（原有2关 + 新增第3关）
	// 第1关（索引0）
	int Level1[8][8] = {
		{0,0,1,1,1,0,0,0},
		{0,0,1,3,1,0,0,0},
		{0,0,1,0,1,1,1,1},
		{1,1,1,4,0,4,3,1},
		{1,3,0,4,6,1,1,1},
		{1,1,1,1,4,1,0,0},
		{0,0,0,1,3,1,0,0},
		{0,0,0,1,1,1,0,0}
	};
	// 第2关（索引1）
	int Level2[8][8] = {
		{0,1,1,1,1,1,1,0},
		{0,1,0,0,0,0,1,0},
		{0,1,0,4,4,0,1,0},
		{1,1,0,4,6,0,1,1},
		{1,0,3,0,0,3,0,1},
		{1,0,3,0,0,0,0,1},
		{1,1,1,1,1,1,1,1},
		{0,0,0,0,0,0,0,0}
	};
	// 新增第3关（索引2，自定义布局，箱子数2）
	int Level3[8][8] = {
		{0,1,1,1,1,1,0,0},
		{0,1,0,0,0,1,0,0},
		{0,1,0,3,4,1,1,1},
		{0,1,0,0,0,0,0,1},
		{0,1,1,0,6,0,0,1},
		{0,0,1,0,3,4,0,1},
		{0,0,1,1,1,1,1,1},
		{0,0,0,0,0,0,0,0}
	};

	// 将3个固定关卡复制到全局Map数组
	for (int i = 0; i < 8; i++) {
		for (int j = 0; j < 8; j++) {
			Map[0][i][j] = Level1[i][j];
			Map[1][i][j] = Level2[i][j];
			Map[2][i][j] = Level3[i][j];
		}
	}

	// 关卡选择
	selectLevel();

	while (1) {
		system("cls");
		int count = 0;
		// 操作提示
		printf("操作提示：W/S/A/D移动，Q/q退出游戏\n");
		drapmap(Map);
		// 确定角色位置
		int i, j;
		for (i = 0; i < 8; i++) {
			for (j = 0; j < 8; j++) {
				if (Map[g_level][i][j] == PLAYER || Map[g_level][i][j] == PLAYER_ON_TARGET)break;
			}
			if (Map[g_level][i][j] == PLAYER || Map[g_level][i][j] == PLAYER_ON_TARGET)break;
		}
		printf("坐标:(%d,%d)\n", i, j);
		// 获取按键
		int input = getch();

		// Q/q退出
		if (input == 'q' || input == 'Q') {
			system("cls");
			printf("感谢游玩！游戏已退出\n");
			return 0;
		}

		// 角色移动逻辑（原有逻辑不变）
		switch (input) {
		case'w':
			if (i - 1 >= 0) {
				if (Map[g_level][i - 1][j] == EMPTY || Map[g_level][i - 1][j] == TARGET) {
					Map[g_level][i - 1][j] += PLAYER;
					Map[g_level][i][j] -= PLAYER;
				}
				else if (Map[g_level][i - 1][j] == BOX || Map[g_level][i - 1][j] == BOX_ON_TARGET) {
					if (i - 2 >= 0 && (Map[g_level][i - 2][j] == EMPTY || Map[g_level][i - 2][j] == TARGET)) {
						Map[g_level][i - 2][j] += BOX;
						Map[g_level][i - 1][j] += 2;
						Map[g_level][i][j] -= PLAYER;
					}
				}
			}
			break;
		case's':
			if (i + 1 < 8) {
				if (Map[g_level][i + 1][j] == EMPTY || Map[g_level][i + 1][j] == TARGET) {
					Map[g_level][i + 1][j] += PLAYER;
					Map[g_level][i][j] -= PLAYER;
				}
				else if (Map[g_level][i + 1][j] == BOX || Map[g_level][i + 1][j] == BOX_ON_TARGET) {
					if (i + 2 < 8 && (Map[g_level][i + 2][j] == EMPTY || Map[g_level][i + 2][j] == TARGET)) {
						Map[g_level][i + 2][j] += BOX;
						Map[g_level][i + 1][j] += 2;
						Map[g_level][i][j] -= PLAYER;
					}
				}
			}
			break;
		case'a':
			if (j - 1 >= 0) {
				if (Map[g_level][i][j - 1] == EMPTY || Map[g_level][i][j - 1] == TARGET) {
					Map[g_level][i][j - 1] += PLAYER;
					Map[g_level][i][j] -= PLAYER;
				}
				else if (Map[g_level][i][j - 1] == BOX || Map[g_level][i][j - 1] == BOX_ON_TARGET) {
					if (j - 2 >= 0 && (Map[g_level][i][j - 2] == EMPTY || Map[g_level][i][j - 2] == TARGET)) {
						Map[g_level][i][j - 2] += BOX;
						Map[g_level][i][j - 1] += 2;
						Map[g_level][i][j] -= PLAYER;
					}
				}
			}
			break;
		case'd':
			if (j + 1 < 8) {
				if (Map[g_level][i][j + 1] == EMPTY || Map[g_level][i][j + 1] == TARGET) {
					Map[g_level][i][j + 1] += PLAYER;
					Map[g_level][i][j] -= PLAYER;
				}
				else if (Map[g_level][i][j + 1] == BOX || Map[g_level][i][j + 1] == BOX_ON_TARGET) {
					if (j + 2 < 8 && (Map[g_level][i][j + 2] == EMPTY || Map[g_level][i][j + 2] == TARGET)) {
						Map[g_level][i][j + 2] += BOX;
						Map[g_level][i][j + 1] += 2;
						Map[g_level][i][j] -= PLAYER;
					}
				}
			}
			break;
		}

		// 统计已归位箱子
		for (int m = 0; m < 8; m++) {
			for (int n = 0; n < 8; n++) {
				if (Map[g_level][m][n] == BOX_ON_TARGET)count++;
			}
		}

		// 通关判断（适配3个固定关卡 + 1个随机关卡）
		if (count == g_boxnum[g_level]) {
			system("cls");
			drapmap(Map);
			printf("本关通关！\n");
			// 随机关卡通关后逻辑（原有不变）
			if (g_level == 3) {
				printf("按R/r重新生成随机关卡，按Q/q退出游戏，按其他键返回关卡选择...\n");
				int wait_input = getch();
				if (wait_input == 'r' || wait_input == 'R') {
					srand((unsigned int)time(NULL));
					generateRandomLevel();
					continue;
				} else if (wait_input == 'q' || wait_input == 'Q') {
					printf("感谢游玩！游戏已退出\n");
					return 0;
				} else {
					selectLevel(); // 返回关卡选择
					continue;
				}
			} else if (g_level < g_totalFixedLevels - 1) {
				// 固定关卡通关后切换下一关（0→1→2）
				printf("即将进入下一关，按任意键继续...（按Q/q可退出）\n");
				int wait_input = getch();
				if (wait_input == 'q' || wait_input == 'Q') {
					printf("感谢游玩！游戏已退出\n");
					return 0;
				}
				g_level++;
			} else {
				// 所有固定关卡（3个）通关提示
				printf("恭喜你！所有固定关卡全部通关！\n");
				getch();
				break;
			}
		}
	}
	return 0;
}
