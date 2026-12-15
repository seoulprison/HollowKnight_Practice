#include "Core/Game.h"

#include <algorithm>
#include <cmath>
#include <iostream>

#include "Audio/SoundManager.h"

using namespace sf;
using std::cout;
using std::endl;

//=====================================================================
// 작은 도우미 함수들 (이 파일 안에서만 사용)
//=====================================================================
namespace
{
	// 텍스트의 기준점(origin)을 글자 한가운데로 옮긴다.
	void CenterOrigin(Text& text)
	{
		FloatRect bounds = text.getLocalBounds();

		text.setOrigin(Vector2f(
			bounds.position.x + bounds.size.x / 2.f,
			bounds.position.y + bounds.size.y / 2.f));
	}

	// 문자열 / 크기 / 색 / 외곽선을 한 번에 설정한다.
	void StyleText(Text& text,
		const String& content,
		unsigned characterSize,
		Color fillColor,
		Color outlineColor = Color::Black,
		float outlineThickness = 0.f)
	{
		text.setString(content);
		text.setCharacterSize(characterSize);
		text.setFillColor(fillColor);
		text.setOutlineColor(outlineColor);
		text.setOutlineThickness(outlineThickness);
	}

	// 반복 재생 음악을 시작한다.
	void PlayLoopingMusic(Music& music)
	{
		music.setLooping(true);
		music.setVolume(Config::MusicVolume);
		music.play();
	}

	bool OpenMusic(Music& music, const std::string& path, const char* errorMessage)
	{
		if (!music.openFromFile(path))
		{
			cout << errorMessage << endl;
			return false;
		}
		return true;
	}

	// 사각형의 중심 좌표
	Vector2f CenterOf(const FloatRect& rect)
	{
		return Vector2f(
			rect.position.x + rect.size.x / 2.f,
			rect.position.y + rect.size.y / 2.f);
	}
}

//=====================================================================
// OneShotEffect
//=====================================================================
void OneShotEffect::Load(const std::string& firstFramePath,
	const std::string& folderPath,
	const std::string& filePrefix,
	int frameCount)
{
	if (texture.loadFromFile(firstFramePath))
	{
		sprite.setTexture(texture, true);
	}

	animation.LoadFrames(folderPath, filePrefix, frameCount);

	Vector2u size = texture.getSize();
	sprite.setOrigin(Vector2f(size.x / 2.f, size.y / 2.f));
}

void OneShotEffect::Play(const Vector2f& position)
{
	sprite.setPosition(position);
	animation.E_Reset(sprite);
	isPlaying = true;
}

void OneShotEffect::Update(float deltaTime)
{
	if (!isPlaying)
	{
		return;
	}

	animation.E_Update(deltaTime, sprite);

	if (animation.E_IsFinished())
	{
		isPlaying = false;
	}
}

void OneShotEffect::Draw(RenderWindow& window) const
{
	if (isPlaying)
	{
		window.draw(sprite);
	}
}

//=====================================================================
// 초기화
//=====================================================================
bool Game::Init()
{
	//==================== 창을 만들기 전에 필요한 리소스 ====================//
	if (!menuTitleTexture.loadFromFile("Assets/Menu/vheart_title.png"))
	{
		cout << "타이틀 이미지 로드 실패" << endl;
		return false;
	}
	menuTitleSprite.setTexture(menuTitleTexture, true);

	if (!OpenMusic(titleMusic, "Assets/Music/26.-Hollow-Knight.wav", "타이틀 음악을 불러오는데 실패했습니다!") ||
		!OpenMusic(bossRoomMusic, "Assets/Music/Hornet - S45 HORNET-110.wav", "보스방 음악을 불러오는데 실패했습니다.") ||
		!OpenMusic(exploreMusic, "Assets/Music/Greenpath main - S5 Green Path Main.wav", "탐험 음악을 불러오는데 실패했습니다. ") ||
		!OpenMusic(clearMusic, "Assets/Music/02.-Souls-of-Fire-_Extended_.wav", "Clear음악을 불러오는 데 실패했습니다. "))
	{
		return false;
	}

	// 메뉴 배경 애니메이션
	if (menuAnimation.Load("Assets/MenuVideo", 40))
	{
		menuAnimation.Reset(menuBackgroundSprite);
		menuBackgroundSprite.setScale(Vector2f(1280.f / 960.f, 720.f / 540.f));
	}
	else
	{
		cout << "메뉴 애니메이션 로드 실패" << endl;
	}

	//==================== 창 ====================//
	window.create(VideoMode({ Config::WindowWidth, Config::WindowHeight }), "HollowKnight");
	window.setFramerateLimit(60);

	//==================== 배경 ====================//
	if (!bossBackgroundTexture.loadFromFile("Assets/HollowKnihgtanimation/Boss_background.png"))
	{
		cout << "보스방 배경 로드 실패" << endl;
		return false;
	}
	bossBackgroundSprite.setTexture(bossBackgroundTexture, true);

	// 배경 크기를 창 크기에 맞추기
	Vector2u textureSize = bossBackgroundTexture.getSize();
	Vector2u windowSize = window.getSize();
	bossBackgroundSprite.setScale(Vector2f(
		static_cast<float>(windowSize.x) / static_cast<float>(textureSize.x),
		static_cast<float>(windowSize.y) / static_cast<float>(textureSize.y)));

	// 탐험용 배경 (Knight 발 높이에 맞춘 보정값 -20)
	if (!explorationTexture.loadFromFile("Assets/Maps/ExplorationWorld_layout_v1.png"))
	{
		cout << "탐험 배경 로드 실패" << endl;
	}
	explorationSprite.setTexture(explorationTexture, true);
	explorationSprite.setPosition({ 0.f, -20.f });

	exploreView = window.getDefaultView();

	//==================== 폰트 ====================//
	if (!menuFont.openFromFile("Assets/Font/TrajanPro-Regular.ttf"))
	{
		cout << "메뉴 폰트 로드 실패" << endl;
	}

	if (!dialogueFont.openFromFile("Assets/Font/NotoSansKR-Regular.ttf"))
	{
		cout << "대화 폰트 로드 실패" << endl;
		return false;
	}

	SetupTexts();
	SetupEffects();

	// 타이틀 음악은 게임을 켰을 때 한 번 재생
	PlayLoopingMusic(titleMusic);

	return true;
}

void Game::SetupTexts()
{
	// 메인 메뉴
	StyleText(startText, "PRESS ENTER TO START", 26, Color::White);
	CenterOrigin(startText);
	startText.setPosition(Vector2f(670.f, 520.f));

	// 조작 안내문
	auto SetupGuideText = [](Text& text, const std::string& content, Vector2f position)
	{
		StyleText(text, content, 22, Color(210, 230, 225), Color(0, 0, 0, 220), 2.f);
		text.setPosition(position);
	};

	SetupGuideText(moveText, "LEFT / RIGHT    MOVE", Vector2f(300.f, 290.f));
	SetupGuideText(jumpText, "Z    JUMP", Vector2f(300.f, 324.f));
	SetupGuideText(attackText, "X    ATTACK", Vector2f(300.f, 358.f));
	SetupGuideText(focusText, "C + HOLD    HEAL", Vector2f(300.f, 392.f));
	SetupGuideText(attackUpDownText, "UP / DOWN + X    DIRECTIONAL ATTACK", Vector2f(300.f, 426.f));

	// 보스방 입구 (탐험 월드 좌표)
	StyleText(inspectText, "INSPECT", 22, Color::White, Color::Black, 2.f);
	StyleText(inspectKeyText, "E", 28, Color::White, Color::Black, 2.f);
	inspectText.setPosition(Vector2f(2630.f, 445.f));
	inspectKeyText.setPosition(Vector2f(2675.f, 475.f));

	// Shade 흡수 (위치는 Shade를 따라 렌더링 때 정함)
	StyleText(absorbText, "ABSORB", 22, Color::White, Color::Black, 2.f);
	StyleText(absorbKeyText, "E", 28, Color::White, Color::Black, 2.f);

	// 호넷 대화
	StyleText(hornetDialogueText, "", 25, Color::White, Color::Black, 2.f);
	hornetDialogueText.setPosition(Vector2f(480.f, 500.f));

	StyleText(dialogueGuideText, "PRESS ENTER", 20, Color(200, 200, 200), Color::Black, 2.f);
	CenterOrigin(dialogueGuideText);
	dialogueGuideText.setPosition(Vector2f(640.f, 700.f));

	StyleText(hornetNameText, "HORNET", 20, Color::White, Color::Black, 2.f);
	CenterOrigin(hornetNameText);
	hornetNameText.setPosition(Vector2f(950.f, 675.f));

	hornetDialogues =
	{
		L"Come no closer, ghost.",
		L"I've seen you, \ncreeping through \nthe undergrowth, \nstalking me.",
		L"This old kingdom...\n A terrible thing awakens. \nI can smell it in the air...",
		L"I know what you are. \nI know what you'd try to do. \nI can't allow it."
	};

	// 클리어 보상 위의 INSPECT / E
	const Vector2f giftPos = Config::ClearGiftPosition;
	const float giftTop = giftPos.y - Config::ClearGiftRadius;

	StyleText(clearGiftInspectText, "INSPECT", 25, Color::White);
	CenterOrigin(clearGiftInspectText);
	clearGiftInspectText.setPosition(Vector2f(giftPos.x, giftTop - 150.f));

	StyleText(clearGiftKeyText, "E", 25, Color::White);
	{
		// TODO(버그 의심): 원래 코드를 그대로 옮겼다.
		// size 대신 position을 사용하고 있어서 가운데 정렬이 되지 않는다.
		// 고치려면 이 블록을 CenterOrigin(clearGiftKeyText); 로 바꾸면 된다.
		FloatRect b = clearGiftKeyText.getLocalBounds();
		clearGiftKeyText.setOrigin(Vector2f(
			b.position.x + b.position.x / 2.f,
			b.position.y + b.position.y / 2.f));
	}
	clearGiftKeyText.setPosition(Vector2f(giftPos.x, giftTop - 100.f));

	// 클리어 화면
	StyleText(clearText, "CLEAR", 72, Color::White);
	CenterOrigin(clearText);
	clearText.setPosition(Vector2f(640.f, 240.f));

	StyleText(defeatedText, "HORNET DEFEATED", 30, Color::White);
	CenterOrigin(defeatedText);
	defeatedText.setPosition(Vector2f(640.f, 340.f));

	StyleText(returnText, "PRESS R TO RETURN TO TITLE", 20, Color::White);
	CenterOrigin(returnText);
	returnText.setPosition(Vector2f(640.f, 570.f));
}

void Game::SetupEffects()
{
	//==================== 대화창 PopOut ====================//
	if (!popOutTexture.loadFromFile("Assets/HollowKnihgtanimation/Dialogue_Sprite/PopOut/Dream Up_000.png"))
	{
		cout << "대화창 이미지 로드 실패" << endl;
	}
	dialogueSprite.setTexture(popOutTexture, true);

	dialoguePopOutAnimation.LoadFrames("Assets/HollowKnihgtanimation/Dialogue_Sprite/PopOut", "Dream Up", 5);

	const Vector2u dialogueSize = popOutTexture.getSize();
	dialogueSprite.setOrigin(Vector2f(dialogueSize.x / 2.f, dialogueSize.y / 2.f));
	dialogueSprite.setScale(Vector2f(0.55f, 0.55f));
	dialogueSprite.setPosition(Vector2f(640.f, 560.f));

	currentDialoguePhase = dialoguePhase::popOut;
	dialoguePopOutAnimation.E_Reset(dialogueSprite);

	//==================== 클리어 보상 ====================//
	if (!clearGiftTexture.loadFromFile(
		"Assets/HollowKnihgtanimation/WhiteBrand/"
		"King_s Brand - white_brand_animation_000.png"))
	{
		cout << "Clear Gift 애니메이션을 불러오지 못했습니다." << endl;
	}
	clearGiftSprite.setTexture(clearGiftTexture, true);

	clearGiftAnimation.LoadFrames(
		"Assets/HollowKnihgtanimation/WhiteBrand",
		"King_s Brand - white_brand_animation",
		9);

	clearGiftSprite.setOrigin(Vector2f(clearGiftTexture.getSize().x / 2.f, clearGiftTexture.getSize().y / 2.f));
	clearGiftSprite.setScale(Vector2f(0.6f, 0.6f));
	clearGiftSprite.setPosition(Vector2f(620.f, 600.f));

	//==================== 피격 이펙트 ====================//
	knightHitEffect.Load(
		"Assets/HollowKnihgtanimation/Effect_Sprite/Hit_crack/HitCrack_000.png",
		"Assets/HollowKnihgtanimation/Effect_Sprite/Hit_crack", "HitCrack", 3);

	hornetHitEffect.Load(
		"Assets/HollowKnihgtanimation/Effect_Sprite/Sword_Onstrike/Sword_000.png",
		"Assets/HollowKnihgtanimation/Effect_Sprite/Sword_Onstrike", "Sword", 3);
}

//=====================================================================
// 메인 루프
//=====================================================================
void Game::Run()
{
	while (window.isOpen())
	{
		float deltaTime = frameClock.restart().asSeconds();

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<Event::Closed>())
			{
				window.close();
			}
		}

		Update(deltaTime);
		Render();
	}
}

void Game::Update(float deltaTime)
{
	knightHitEffect.Update(deltaTime);
	hornetHitEffect.Update(deltaTime);

	// switch가 아니라 if를 순서대로 쓰는 이유:
	// 한 상태에서 다른 상태로 바뀌면, 같은 프레임에 바로 다음 상태의
	// 업데이트도 실행되던 원래 동작을 그대로 유지하기 위해서다.
	// (예: 보스방 입장 -> 같은 프레임에 대화 애니메이션 시작)
	if (IsExploring())
	{
		UpdateExploration(deltaTime);
	}
	else
	{
		// 탐험 상태가 아닐 때 키 기록 초기화
		wasInteractKeyDown = false;
	}

	if (gamestate == GameState::MainMenu)       UpdateMainMenu(deltaTime);
	if (gamestate == GameState::HornetDialogue) UpdateDialogue(deltaTime);
	if (gamestate == GameState::InBattle)       UpdateBattle(deltaTime);
	if (gamestate == GameState::Defeat)         UpdateDefeat();
	if (gamestate == GameState::Victory)        UpdateVictory(deltaTime);
	if (gamestate == GameState::Clear)          UpdateClear();

	// 기사 피격 이펙트
	Vector2f hitPosition;
	if (knight.ConsumeHitEffect(hitPosition))
	{
		Vector2f knightPos = knight.GetPosition();
		knightHitEffect.Play(Vector2f(knightPos.x + 25.f, knightPos.y + 25.f));
	}

	// TODO(버그 의심): 원래 코드처럼 기사 피격 이펙트를 프레임당 두 번 업데이트한다.
	// (함수 맨 위에서 한 번 + 여기서 한 번) 그래서 이 이펙트만 2배 빠르게 재생된다.
	// 의도한 것이 아니라면 아래 줄을 지우면 된다.
	knightHitEffect.Update(deltaTime);
}

//=====================================================================
// 상태별 업데이트
//=====================================================================
void Game::UpdateExploration(float deltaTime)
{
	knight.SetMoveRange(Config::ExploreLeft, Config::ExploreRight);
	knight.Update(deltaTime, hornet, false);

	bool isInteractKeyDown = Keyboard::isKeyPressed(Keyboard::Key::E);
	bool interactPressed = isInteractKeyDown && !wasInteractKeyDown;

	if (shadeExists)
	{
		UpdateShadeInExploration(deltaTime, interactPressed);
	}

	// 카메라가 기사를 따라가되 맵 밖은 보이지 않게
	float cameraX = std::clamp(knight.GetPosition().x, Config::CameraMinX, Config::CameraMaxX);
	exploreView.setCenter(Vector2f(cameraX, 360.f));

	// TODO(버그 의심): Shade 흡수와 같은 E 입력으로 보스방에도 들어갈 수 있다.
	// (Shade 생성 위치 2600이 입구 범위 2550~2820 안에 있음)
	if (IsNearBossEntrance() && interactPressed)
	{
		EnterBossRoom();
	}

	wasInteractKeyDown = isInteractKeyDown;
}

void Game::UpdateShadeInExploration(float deltaTime, bool interactPressed)
{
	shade.Update(deltaTime, knight.GetPosition());

	if (shade.IsAlive())
	{
		// Shade와 기사의 몸이 닿으면 기사 피격
		if (knight.GetGlobalBounds().findIntersection(shade.GetGlobalBounds()) &&
			shade.CanDamageKnight())
		{
			knight.knighTakeDamage(shade.GetPosition(), shade.GetPosition());
			shade.RestartAttackCooldown();

			if (!knight.isKnightAlive())
			{
				gamestate = GameState::Defeat;
				defeatClock.restart();
			}
		}

		// 기사의 공격과 Shade가 충돌
		if (knight.IsAttacking() &&
			knight.GetAttackGlobalBounds().findIntersection(shade.GetGlobalBounds()) &&
			shade.CanTakeDamage())
		{
			Vector2f attackCenter = CenterOf(knight.GetAttackGlobalBounds());

			shade.TakeDamage();
			shade.RestartDamageCooldown();

			hornetHitEffect.Play(attackCenter);

			cout << "Shade 피격" << endl;

			if (shade.IsDefeated())
			{
				cout << "Shade 처치" << endl;
			}
		}
	}

	// 쓰러진 Shade 근처에서 E -> 흡수
	if (shade.IsDefeated() && IsNearDefeatedShade() && interactPressed)
	{
		knight.setMaxSoul(Config::NormalMaxSoul);
		knight.RestoreSoulToMax();

		shadeExists = false;

		cout << "Shade 흡수 완료" << endl;
	}
}

void Game::UpdateMainMenu(float deltaTime)
{
	menuAnimation.Update(deltaTime, menuBackgroundSprite);

	if (Keyboard::isKeyPressed(Keyboard::Key::Enter))
	{
		titleMusic.stop();
		PlayLoopingMusic(exploreMusic);

		gamestate = GameState::Bench;
		RespawnKnightAtBench();
		cout << "Bench상태 진입" << endl;
	}

	if (Keyboard::isKeyPressed(Keyboard::Key::Escape))
	{
		window.close();
	}
}

void Game::UpdateDialogue(float deltaTime)
{
	hornet.UpdateDialogueAnimation(deltaTime);

	if (currentDialoguePhase == dialoguePhase::popOut)
	{
		dialoguePopOutAnimation.E_Update(deltaTime, dialogueSprite);

		if (dialoguePopOutAnimation.E_IsFinished())
		{
			currentDialoguePhase = dialoguePhase::talking;
		}
	}
	else if (currentDialoguePhase == dialoguePhase::talking)
	{
		bool enterDown = Keyboard::isKeyPressed(Keyboard::Key::Enter);

		if (enterDown && !wasDialogueEnterDown)
		{
			dialogueIndex++;

			if (dialogueIndex < hornetDialogues.size())
			{
				hornetDialogueText.setString(hornetDialogues[dialogueIndex]);
				GetSoundManager().PlayHornetDialogue(static_cast<int>(dialogueIndex));
			}
			else
			{
				// 대화가 끝나면 전투 시작
				hornet.HornetReset(Config::HornetStartX, Config::GroundY);
				StartBossFight();
			}
		}

		wasDialogueEnterDown = enterDown;
	}
}

void Game::UpdateBattle(float deltaTime)
{
	knight.Update(deltaTime, hornet, true);

	Vector2f hornetHitPosition;
	if (hornet.ConsumeHitEffect(hornetHitPosition))
	{
		hornetHitEffect.Play(hornetHitPosition);
	}

	if (knight.isKnightAlive())
	{
		hornet.Update(deltaTime, knight.GetPosition(), knight.IsInAir());
	}

	if (!knight.isKnightAlive())
	{
		// 기사 Death 애니메이션이 모두 끝난 후
		if (knight.IsDeathAnimationFinished())
		{
			gamestate = GameState::Defeat;
			defeatClock.restart();

			// 바로 Shade를 만들지 않고, 벤치 부활 이후 생성하도록 예약
			pendingShadeSpawn = true;
			shadeExists = false;

			// Shade 페널티
			knight.setMaxSoul(Config::ShadePenaltyMaxSoul);
		}
	}
	else if (hornet.IsEscapeFinished())
	{
		gamestate = GameState::Victory;

		bossRoomMusic.stop();
		PlayLoopingMusic(clearMusic);
	}
}

void Game::UpdateDefeat()
{
	if (defeatClock.getElapsedTime().asSeconds() < Config::DefeatDelay)
	{
		return;
	}

	bossRoomMusic.stop();
	PlayLoopingMusic(exploreMusic);

	// 기사 벤치 부활
	knight.setMaxSoul(Config::ShadePenaltyMaxSoul);
	RespawnKnightAtBench();

	// 기사 부활이 설정된 후 Shade 생성
	if (pendingShadeSpawn)
	{
		shade.shadeReset(Config::ShadeSpawnX, Config::ShadeSpawnY);
		shadeExists = true;
		pendingShadeSpawn = false;
	}

	gamestate = GameState::Bench;
}

void Game::UpdateVictory(float deltaTime)
{
	knight.SetMoveRange(Config::ArenaLeft, Config::ArenaRight);
	knight.Update(deltaTime, hornet, false);

	float distanceX = std::abs(knight.GetPosition().x - Config::ClearGiftPosition.x);
	bool isNearClearGift = distanceX <= Config::ClearGiftRadius + Config::ClearGiftInteractRange;

	clearGiftAnimation.E_UpdateLoop(deltaTime, clearGiftSprite);

	if (isNearClearGift && Keyboard::isKeyPressed(Keyboard::Key::E))
	{
		gamestate = GameState::Clear;
	}
}

void Game::UpdateClear()
{
	// TODO(버그 의심): 타이틀로 돌아가도 타이틀 음악이 다시 재생되지 않는다.
	if (Keyboard::isKeyPressed(Keyboard::Key::R))
	{
		clearMusic.stop();
		gamestate = GameState::MainMenu;
	}
}

//=====================================================================
// 상태 전환 / 공통 동작
//=====================================================================
void Game::EnterBossRoom()
{
	knight.SetPosition(Vector2f(Config::ArenaKnightStartX, Config::GroundY));
	hornet.HornetReset(Config::HornetStartX, Config::GroundY);
	knight.SetMoveRange(Config::ArenaLeft, Config::ArenaRight);

	if (!hasMetHornet)
	{
		// 최초 한 번만 대화 연출
		hasMetHornet = true;
		dialogueIndex = 0;

		hornetDialogueText.setString(hornetDialogues[dialogueIndex]);
		GetSoundManager().PlayHornetDialogue(static_cast<int>(dialogueIndex));

		hornet.StartDialogueAnimation();
		gamestate = GameState::HornetDialogue;
	}
	else
	{
		// 재도전에서는 대화 생략
		StartBossFight();
	}
}

void Game::StartBossFight()
{
	exploreMusic.stop();
	PlayLoopingMusic(bossRoomMusic);

	GetSoundManager().PlayHornetBossFightStart();
	gamestate = GameState::InBattle;
}

void Game::RespawnKnightAtBench()
{
	knight.Reset(Config::BenchSpawnX, Config::GroundY);
	knight.StartRespawnAnimation();
	knight.SetMoveRange(Config::ExploreLeft, Config::ExploreRight);
}

bool Game::IsExploring() const
{
	return gamestate == GameState::Bench ||
		gamestate == GameState::Corridor ||
		gamestate == GameState::BossEntrance;
}

bool Game::IsNearBossEntrance() const
{
	float playerX = knight.GetPosition().x;
	return playerX >= Config::BossEntranceMinX && playerX <= Config::BossEntranceMaxX;
}

bool Game::IsNearDefeatedShade() const
{
	float distanceX = knight.GetPosition().x - shade.GetPosition().x;
	return std::abs(distanceX) <= Config::ShadeAbsorbRange;
}

//=====================================================================
// 렌더링
//=====================================================================
void Game::Render()
{
	window.clear(Color::Black);

	switch (gamestate)
	{
	case GameState::MainMenu:       RenderMainMenu();    break;
	case GameState::HornetDialogue: RenderDialogue();    break;
	case GameState::InBattle:       RenderBattle();      break;
	case GameState::Defeat:         window.setView(window.getDefaultView()); break;
	case GameState::Victory:        RenderVictory();     break;
	case GameState::Clear:          RenderClear();       break;
	default:                        RenderExploration(); break;
	}

	window.display();
}

void Game::RenderMainMenu()
{
	window.setView(window.getDefaultView());

	window.draw(menuBackgroundSprite);
	window.draw(menuTitleSprite);
	window.draw(startText);
}

void Game::RenderDialogue()
{
	window.setView(window.getDefaultView());

	// 보스방 안에서 둘 다 가만히 표시
	window.draw(bossBackgroundSprite);
	knight.Render(window);
	hornet.Render(window);

	window.draw(dialogueSprite);

	if (currentDialoguePhase == talking)
	{
		window.draw(hornetDialogueText);
		window.draw(dialogueGuideText);
		window.draw(hornetNameText);
	}

	battleui.Render(window, knight, shade, shadeExists);
}

void Game::RenderBattle()
{
	window.setView(window.getDefaultView());

	window.draw(bossBackgroundSprite);

	knight.Render(window);
	hornet.Render(window);

	knightHitEffect.Draw(window);
	hornetHitEffect.Draw(window);

	battleui.Render(window, knight, shade, shadeExists);
}

void Game::RenderVictory()
{
	window.setView(window.getDefaultView());

	window.draw(bossBackgroundSprite);
	knight.Render(window);

	window.draw(clearGiftSprite);
	window.draw(clearGiftInspectText);
	window.draw(clearGiftKeyText);
}

void Game::RenderClear()
{
	window.setView(window.getDefaultView());

	window.draw(clearText);
	window.draw(defeatedText);
	window.draw(returnText);
}

void Game::RenderExploration()
{
	window.setView(exploreView);

	window.draw(explorationSprite);
	knight.Render(window);

	if (shadeExists)
	{
		shade.Render(window);

		knightHitEffect.Draw(window);
		hornetHitEffect.Draw(window);

		if (shade.IsDefeated() && IsNearDefeatedShade())
		{
			Vector2f shadePos = shade.GetPosition();

			absorbText.setPosition(Vector2f(shadePos.x - 45.f, shadePos.y - 100.f));
			absorbKeyText.setPosition(Vector2f(shadePos.x - 5.f, shadePos.y - 70.f));

			window.draw(absorbText);
			window.draw(absorbKeyText);
		}
	}

	if (IsNearBossEntrance())
	{
		window.draw(inspectText);
		window.draw(inspectKeyText);
	}

	if ((gamestate == GameState::Bench || gamestate == GameState::Corridor) &&
		knight.GetPosition().x < Config::GuideTextVisibleMaxX)
	{
		window.draw(moveText);
		window.draw(jumpText);
		window.draw(attackText);
		window.draw(focusText);
		window.draw(attackUpDownText);
	}

	// HUD는 카메라와 상관없이 화면 고정
	window.setView(window.getDefaultView());
	battleui.Render(window, knight, shade, shadeExists);
}
