#pragma once
#include "Math/Transform.h"
#include "Math/Vector.h"

//3Dの物(Engineが持ち、自動で描く)
class Model
{
public:
	Transform transform;								//位置・回転・拡大
	Vector4 color = { 1.0f, 1.0f, 1.0f, 1.0f };			//RGBA(画像に掛ける色)
	int texture = -1;									//画像の番号
	bool visible = true;								//falseなら描かない

	void SetMesh(int mesh) { m_mesh = mesh; }			//形を差し替える(LoadMeshの番号)
	int GetMesh() const { return m_mesh; }				//今の形の番号

private:
	friend class Engine;								//作るときはEngineが設定する
	int m_mesh = -1;									//形の番号
};
