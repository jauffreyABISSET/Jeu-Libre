#include "pch.h"
#include "LogInScene.h"
#include "SceneLobby.h"
#include "Biome3.h"
#include "AppClient.h"

LogInScene::LogInScene()
{
}

void LogInScene::Init()
{
	AppClient* app = nullptr;
	if (AppManager::GetApp())
		app = AppManager::GetApp()->GetAppInstance<AppClient>();

	m_socket = app ? app->GetSocket() : nullptr;

	Entity* cam = CreateEntity();
	cam->AddScript<ScriptCamera>();

	float buttonWidth = 4.f;
	float buttonHeight = 2.f;
	float texteWidth = 5.f;
	float texteHeight = 6.f;
	float buttonSpacing = 100;
	float screenWidth = GameManager::GetInstance()->GetWindow()->GetClientWidth();
	float screenHeight = GameManager::GetInstance()->GetWindow()->GetClientHeight();
	float screenRatio = screenWidth / screenHeight;

	//Game Title
	Entity* MainTitle = CreateEntity();
	MainTitle->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 3.5f));
	MainTitle->m_transform.SetScale(XMFLOAT2(texteWidth * 1.3, texteHeight * 1.3));
	MainTitle->AddComponent<ComponentText>()->SetFont("Pixel");
	MainTitle->GetComponent<ComponentText>()->SetText("SUBMIT OF THE DIVINE");
	m_buttons.push_back(MainTitle);

	//Background
	Entity* background = CreateEntity();
	background->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY()));
	background->m_transform.SetScale(XMFLOAT2(6, 8.5));
	background->AddComponent<ComponentSprite>()->SetSprite("BackGroundMainMenu");
	m_buttons.push_back(background);
	//Name
	Entity* NameBackground = CreateEntity();
	NameBackground->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 2));
	NameBackground->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	NameBackground->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");
	m_buttons.push_back(NameBackground);

	Entity* labelName = CreateEntity();
	labelName->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 2));
	labelName->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelName->AddComponent<ComponentText>()->SetFont("Pixel");
	labelName->GetComponent<ComponentText>()->SetText("Name");
	m_buttons.push_back(labelName);

	NameBackground->AddComponent<ComponentButton>()->SetOnClickUp([this, labelName]() { EnterUserName(labelName); });

	//button Password
	Entity* passwordBackground = CreateEntity();
	passwordBackground->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing));
	passwordBackground->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	passwordBackground->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");
	m_buttons.push_back(passwordBackground);

	Entity* labelpassWord = CreateEntity();
	labelpassWord->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing));
	labelpassWord->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelpassWord->AddComponent<ComponentText>()->SetFont("Pixel");
	labelpassWord->GetComponent<ComponentText>()->SetText("Password");
	m_buttons.push_back(labelpassWord);

	passwordBackground->AddComponent<ComponentButton>()->SetOnClickUp([this, labelpassWord]() { EnterPassword(labelpassWord); });

	//button LogIn
	Entity* buttonLogIn = CreateEntity();
	buttonLogIn->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight));
	buttonLogIn->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	buttonLogIn->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");
	m_buttons.push_back(buttonLogIn);

	Entity* labelLogIn = CreateEntity();
	labelLogIn->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight));
	labelLogIn->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelLogIn->AddComponent<ComponentText>()->SetFont("Pixel");
	labelLogIn->GetComponent<ComponentText>()->SetText("LogIn");
	m_buttons.push_back(labelLogIn);

	buttonLogIn->AddComponent<ComponentButton>()->SetOnClickUp([this]() { LogIn(); });

	//Register
	Entity* buttonRegister = CreateEntity();
	buttonRegister->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing));
	buttonRegister->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	buttonRegister->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");
	buttonRegister->AddComponent<ComponentButton>()->SetOnClickUp([this]() { Register(); });
	m_buttons.push_back(buttonRegister);

	Entity* labelRegister = CreateEntity();
	labelRegister->m_transform.SetPosition(DirectX::XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing));
	labelRegister->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelRegister->AddComponent<ComponentText>()->SetFont("Pixel");
	labelRegister->GetComponent<ComponentText>()->SetText("Register");
	m_buttons.push_back(labelRegister);

	//Exit
	Entity* buttonExit = CreateEntity();
	buttonExit->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 2));
	buttonExit->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	buttonExit->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");
	buttonExit->AddComponent<ComponentButton>()->SetOnClickUp([this]() { Exit(); });
	m_buttons.push_back(buttonExit);

	Entity* labelExit = CreateEntity();
	labelExit->m_transform.SetPosition(DirectX::XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 2));
	labelExit->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelExit->AddComponent<ComponentText>()->SetFont("Pixel");
	labelExit->GetComponent<ComponentText>()->SetText("Exit");
	m_buttons.push_back(labelExit);

	//Secret Credits
	Entity* credits = CreateEntity();
	credits->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 6.f));
	credits->m_transform.SetScale(XMFLOAT2(texteWidth * 1.1f, texteHeight * 1.1f));
	credits->AddComponent<ComponentText>()->SetFont("Pixel");
	credits->GetComponent<ComponentText>()->SetText("Un Jeu Original Creer Par :");
	m_buttons.push_back(credits);

	Entity* creditsName = CreateEntity();
	creditsName->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 8.f));
	creditsName->m_transform.SetScale(XMFLOAT2(texteWidth * 1.3, texteHeight * 1.3));
	creditsName->AddComponent<ComponentText>()->SetFont("Pixel");
	creditsName->GetComponent<ComponentText>()->SetText(" Lefevre Jonathan \n\n  Abisset Jauffrey \n\n  Faure Ethan ");
	m_buttons.push_back(creditsName);

	//Secret Special Thanks
	Entity* specialThanks = CreateEntity();
	specialThanks->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 12.f));
	specialThanks->m_transform.SetScale(XMFLOAT2(texteWidth * 1.1f, texteHeight * 1.1f));
	specialThanks->AddComponent<ComponentText>()->SetFont("Pixel");
	specialThanks->GetComponent<ComponentText>()->SetText("Remerciements speciaux a :");
	m_buttons.push_back(specialThanks);

	Entity* specialThanksName = CreateEntity();
	specialThanksName->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 14.f));
	specialThanksName->m_transform.SetScale(XMFLOAT2(texteWidth * 1.3, texteHeight * 1.3));
	specialThanksName->AddComponent<ComponentText>()->SetFont("Pixel");
	specialThanksName->GetComponent<ComponentText>()->SetText("Constantinian Maxine");
	m_buttons.push_back(specialThanksName);

	m_errorMessage = CreateEntity();
	m_errorMessage->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 3));
	m_errorMessage->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	m_errorMessage->AddComponent<ComponentText>()->SetFont("Pixel");
	


	m_buttons.push_back(m_errorMessage);
}


void LogInScene::Update(const GameTimer& gt)
{
	if (InputSystem::GetWheelUp()) {
		for (Entity* button : m_buttons) {
			XMFLOAT3 pos = button->m_transform.GetPosition();
			pos.y += 10.f;
			button->m_transform.SetPosition(pos);
		}
	}
	if (InputSystem::GetWheelDown()) {
		for (Entity* button : m_buttons) {
			XMFLOAT3 pos = button->m_transform.GetPosition();
			pos.y -= 10.f;
			button->m_transform.SetPosition(pos);
		}
	}
}

void LogInScene::NetworkSendPacket(UDPSocket* socket)
{
	if (!socket) return;

	// Login
	if (m_tryLogIn.exchange(false))
	{
		if (m_userName.empty() && m_password.empty()) {

			JsonImporter importJson;

			std::pair<std::string, std::string> data = importJson.LoadUserData();

			if (data.first != "" && data.second != "" && m_userName.empty() && m_password.empty()) {
				m_userName = data.first;
				m_password = data.second;

				m_errorMessage->GetComponent<ComponentText>()->SetText("Attempting login...");
			}
			else {
				m_errorMessage->GetComponent<ComponentText>()->SetText("Enter username and password before login.");
				return;
			}
		}

		AppClient* app = AppManager::GetApp()->GetAppInstance<AppClient>();
		if (!app) {
			std::cerr << "LogInScene::NetworkSendPacket - AppClient is null, aborting login send\n";
			return;
		}

		std::string payload = "RequestLogin\n" + m_userName + "\n" + m_password;

		app->SendNetMsg(NetMsg::Login, payload, static_cast<uint32_t>(app->GetID()));

		return;
	}

	// Register
	if (m_tryRegister.exchange(false))
	{
		if (m_userName.empty()) {
			m_errorMessage->GetComponent<ComponentText>()->SetText("Enter username before register.");
			return;
		}

		AppClient* app = AppManager::GetApp()->GetAppInstance<AppClient>();
		if (!app) {
			std::cerr << "LogInScene::NetworkSendPacket - AppClient is null, aborting register send\n";
			return;
		}

		JsonExporter jsonExporter;

		jsonExporter.SaveUserData(m_userName, m_password);

		std::string payload = "RequestRegister\n" + m_userName + "\n" + m_password;

		m_errorMessage->GetComponent<ComponentText>()->SetText("Try To Register...");

		app->SendNetMsg(NetMsg::Register, payload, static_cast<uint32_t>(app->GetID()));
	}
}

void LogInScene::NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort)
{
	if (!data || size == 0) return;

	Bousk::SerializerNetwork::DeserializerNetwork d(data, size);
	Bousk::uint8 rawType = 0;
	if (!d.read(rawType)) return;

	NetMsg type = static_cast<NetMsg>(rawType);
	if (type != NetMsg::Login && type != NetMsg::Register) return;

	std::string msg;
	uint32_t id = 0;
	if (!d.read(msg)) return;
	d.read(id);

	int code = 6;
	if (msg == "ok login") code = 1;
	else if (msg == "user not found") code = 2;
	else if (msg == "password not found") code = 3;
	else if (msg == "ok register") code = 4;
	else if (msg == "username already exist") code = 5;

	m_responseId.store(id);
	m_responseCode.store(code);

	AppClient* app = AppManager::GetApp()->GetAppInstance<AppClient>();

	if (code == 1)
	{
		app->SetOnlineInfos(static_cast<int>(id), app->GetSocket());
		GameManager::GetInstance()->GetSceneManager().SwitchScene<Lobby>();
	}
	if (code == 2)
	{
		m_errorMessage->GetComponent<ComponentText>()->SetText("user not found");
	}
	if (code == 3)
	{
		m_errorMessage->GetComponent<ComponentText>()->SetText("password not found");
	}
	if (code == 4)
	{
		m_errorMessage->GetComponent<ComponentText>()->SetText("Regitered Succes");
	}
	if (code == 5)
	{
		m_errorMessage->GetComponent<ComponentText>()->SetText("username already exist");
	}
}

void LogInScene::EnterUserName(Entity* e)
{
	m_errorMessage->GetComponent<ComponentText>()->SetText("");

	std::string txt;

	std::cout << "Enter Username: ";
	std::getline(std::cin, txt);

	e->GetComponent<ComponentText>()->SetText(txt);
	m_userName = txt;
}

void LogInScene::EnterPassword(Entity* e)
{
	m_errorMessage->GetComponent<ComponentText>()->SetText("");

	std::string txt;

	std::cout << "Enter Password: ";
	std::getline(std::cin, txt);

	m_password = txt;
	std::string hiddenPassword(txt.length(), '*');

	e->GetComponent<ComponentText>()->SetText(hiddenPassword);
}

void LogInScene::LogIn()
{
	m_tryLogIn = true;
}

void LogInScene::Register()
{
	m_tryRegister = true;
}

void LogInScene::Draw(const GameTimer& gt) {}
void LogInScene::Exit() { PostQuitMessage(0); }