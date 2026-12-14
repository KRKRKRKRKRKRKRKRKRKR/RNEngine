#include "Game/GameApp.h"
#include "Engine/Engine.h"
#include "imgui.h"


void GameApp::Init(Engine& engine)
{
	texture1 = engine.LoadTexture(L"Resource/UVChecker1.png");	//Cube用の画像(番号を受け取る)

	Camera& camera = engine.GetCamera();
	camera.transform.position = { 0.0f, 6.0f, -12.0f };		//モデルが全部入るよう後ろ上から
	camera.transform.rotation = { 25.0f, 0.0f, 0.0f };			//少し見下ろす
	camera.fovY = 60;

	InitModels(engine);
}

void GameApp::InitModels(Engine& engine)
{
	//切り替え候補(形と画像を組で持つ)
	int playerMesh = engine.LoadMesh("Resource/Player/Player.obj", 0.2f);	//高さ約11→約2.2
	if (playerMesh >= 0)
	{
		m_meshes.push_back(playerMesh);
		m_meshTextures.push_back(engine.LoadTexture(L"Resource/Player/Player.png"));
		m_meshNames.push_back("Player");
	}
	int cubeMesh = engine.LoadMesh("Resource/Cube.obj");
	if (cubeMesh >= 0)
	{
		m_meshes.push_back(cubeMesh);
		m_meshTextures.push_back(texture1);
		m_meshNames.push_back("Cube");
	}
	if (playerMesh < 0) return;									//Playerが読めなければ置かない

	//同じPlayerを、別々の座標に並べる(奥の列)
	const int playerTexture = m_meshTextures[0];
	const float startX = -4.0f;									//左端
	const float spaceX = 4.0f;									//間隔
	for (int i = 0; i < 3; i++)
	{
		Model* model = engine.CreateModel(playerMesh, playerTexture);
		model->transform.position = { startX + spaceX * i, 0.0f, 4.0f };
		m_placedModels.push_back(model);
	}

	//形を切り替える1体(手前の中央)
	m_switchModel = engine.CreateModel(playerMesh, playerTexture);
	m_switchModel->transform.position = { 0.0f, 0.0f, -3.0f };
	m_switchIndex = 0;
}

void GameApp::SwitchMesh(int index)
{
	if (!m_switchModel || m_meshes.empty()) return;
	const int count = (int)m_meshes.size();
	m_switchIndex = (index % count + count) % count;			//範囲外は反対側へ回す(-1→最後)
	m_switchModel->SetMesh(m_meshes[m_switchIndex]);
	m_switchModel->texture = m_meshTextures[m_switchIndex];		//画像も形に合わせる
}

void GameApp::Update(Engine& engine, float dt)
{
	//ゲーム全体のルール(GameObjectのUpdateの後に呼ばれる)

	const Input& input = engine.GetInput();
	if (input.IsPressed('E')) SwitchMesh(m_switchIndex + 1);	//次の形
	if (input.IsPressed('Q')) SwitchMesh(m_switchIndex - 1);	//前の形
	if (m_switchModel) m_switchModel->transform.rotation.y += 45.0f * dt;	//形が分かるよう回す
}

void GameApp::Draw(Engine& engine)
{
	//その場で描く分(自動描画のModelは書かなくてよい)
	engine.DrawLine({ 0.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f }, { 1.0f, 0.0f, 0.0f, 1.0f });	//x軸 赤
	engine.DrawLine({ 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 1.0f });	//y軸 緑
	engine.DrawLine({ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 1.0f, 1.0f });	//z軸 青

	engine.DrawGrid();														//床(10x10、1マス1)
}

void GameApp::DrawUI(Engine& engine)
{

	const Input& input = engine.GetInput();
	ImGui::Begin("Mouse");										//マウス入力の確認
	ImGui::Text("Position %.0f, %.0f", input.GetMousePosition().x, input.GetMousePosition().y);
	ImGui::Text("Delta    %.0f, %.0f", input.GetMouseDelta().x, input.GetMouseDelta().y);
	ImGui::Text("Wheel    %.1f", input.GetWheel());
	ImGui::Text("L %d  R %d  M %d", input.IsDown(VK_LBUTTON), input.IsDown(VK_RBUTTON), input.IsDown(VK_MBUTTON));
	ImGui::End();

	Camera& camera = engine.GetCamera();
	ImGui::Begin("Camera");										//ゲームのカメラ
	ImGui::DragFloat3("Position", &camera.transform.position.x, 0.01f);
	ImGui::DragFloat3("Rotation", &camera.transform.rotation.x, 0.5f);	//度(x=見下ろす、y=左右を向く)
	ImGui::DragFloat("FovY", &camera.fovY, 0.5f, 10.0f, 120.0f);
	ImGui::End();

	ImGui::Begin("Models");										//3Dモデルの配置・切り替え
	if (m_switchModel)
	{
		ImGui::Text("Switch: %s (Q/E)", m_meshNames[m_switchIndex]);
		for (int i = 0; i < (int)m_meshes.size(); i++)
		{
			if (i > 0) ImGui::SameLine();
			if (ImGui::Button(m_meshNames[i])) SwitchMesh(i);	//押した形にする
		}
	}
	for (size_t i = 0; i < m_placedModels.size(); i++)
	{
		ImGui::PushID((int)i);									//同じラベルを区別
		ImGui::DragFloat3("Position", &m_placedModels[i]->transform.position.x, 0.05f);
		ImGui::PopID();
	}
	ImGui::End();
}
