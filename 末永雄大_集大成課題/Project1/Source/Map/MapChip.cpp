#include "MapChip.h"
#include "DxLib.h"
#include "../GameSetting/GameSetting.h"
#include "MapParameter.h"
#include "Block.h"
#include "../Enemy/Nyanone.h"
#include "../Enemy/NyantwoJump.h"
#include "../Enemy/Canthrowing.h"

MapChipData g_MapChip[MAP_CHIP_Y_NUM][MAP_CHIP_X_NUM] = { 0 };

void LoadMapChipData()
{
	FILE* fp;
	//if (fopen_s(&fp, "Data/Map/Map.bin", "rb") != 0) return;
	//if (fopen_s(&fp, "Data/Map/Map1.bin", "rb") != 0) return;
	if (fopen_s(&fp, "Data/Map/Map2.bin", "rb") != 0) return;

	for (int i = 0; i < MAP_CHIP_Y_NUM; i++)
	{
		for (int j = 0; j < MAP_CHIP_X_NUM; j++)
		{
			int map = fgetc(fp);
			g_MapChip[i][j].mapChip = map;
		}
	}
}

void CreateMap()
{
	for (int i = 0; i < MAP_CHIP_Y_NUM; i++)
	{
		for (int j = 0; j < MAP_CHIP_X_NUM; j++)
		{
			//マップチップに合わせてブロック生成
			MapChipType type = (MapChipType)g_MapChip[i][j].mapChip;

			//MAP_CHIP_NONEの場合は何もしない
			if (type == MAP_CHIP_NONE)continue;

			//インデックスから座標を計算
			VECTOR pos = VGet(j * MAP_CHIP_WIDTH, i * MAP_CHIP_HEIGHT, 0.0f);

			//Nyanone配置
			if (type == NYANONE_SPAWN)
			{
				SpawnNyanone(pos.x, pos.y);
				continue;
			}

			// Nyantwo配置
			if (type == NYANTWO_SPAWN)
			{
				SpawnNyantwo(pos.x, pos.y);
				continue;
			}

			// Can配置
			if (type == CAN_SPAWN)
			{
				SpawnCan(pos.x, pos.y);
				continue;
			}

			// 草原BOSS配置
			if (type == GRASSLAND_BOSS)
			{
				SpawnCan(pos.x, pos.y);
				continue;
			}

			//生成したブロックはMapChipDataで参照しておく
			g_MapChip[i][j].data = CreateBlock(type, pos);
		}
	}
}

MapChipData GetMapChipData(int x, int y)
{
	return g_MapChip[y][x];
}
