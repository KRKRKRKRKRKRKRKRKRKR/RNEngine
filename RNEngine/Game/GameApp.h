#pragma once
#include <vector>							//モデルの一覧
#include "Engine/Game.h"
#include "Math/Vector.h"

class Model;
class Spinner;

//実際のゲームの中身
class GameApp : public Game
{
public:
	void Init(Engine& engine) override;
	void Update(Engine& engine, float dt) override;
	void Draw(Engine& engine) override;
	void DrawUI(Engine& engine) override;

private:
	int texture1 = -1;						//Cube用の画像の番号

	//3Dモデル
	void InitModels(Engine& engine);						//ファイルから読んで配置する
	void SwitchMesh(int index);								//m_switchModelの形と画像をindex番目にする
	std::vector<int> m_meshes;								//読み込んだ形の番号(切り替え候補)
	std::vector<int> m_meshTextures;						//形ごとの画像(m_meshesと同じ並び)
	std::vector<const char*> m_meshNames;					//UI表示用の名前(m_meshesと同じ並び)
	std::vector<Model*> m_placedModels;					//座標を変えて並べたモデル(借りているだけ)
	Model* m_switchModel = nullptr;							//形を切り替えるモデル
	int m_switchIndex = 0;									//今の形がm_meshesの何番目か
};
