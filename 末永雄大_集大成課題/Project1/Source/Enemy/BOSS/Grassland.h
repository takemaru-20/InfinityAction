#pragma once
#include "../Enemyparameter.h"

// プロトタイプ宣言
void InitGrassland();
void LoadGrassland();
void StarGrassland();
void StepGrassland();
void UpdateGrassland();
void DrawGrassland();
void FinGrassland();

// マップから敵を生成
void SpawnGrassland(float x, float y);

EnemyGrasslandData* GeGrassland();

//当たり判定
void GrasslandHitPlayer(int index);
void GrasslandHitPlayerBullet(int index);