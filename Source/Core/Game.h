#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>

#include "Hornet/Hornet.h"
#include "Knight/Knight.h"
#include "Shade/Shade.h"
#include "UI/BattleUI.h"
#include "UI/MainMenuAnimation.h"
#include "Effects/EffectEtcAnimation.h"

//=====================================================================
// 게임 전체에서 쓰는 숫자들을 한 곳에 모아둔다. (매직 넘버 제거)
// 숫자를 바꾸고 싶으면 여기만 고치면 된다.
//=====================================================================
namespace Config
{
	constexpr unsigned WindowWidth = 1280;
	constexpr unsigned WindowHeight = 720;

	constexpr float GroundY = 620.f;
	constexpr float MusicVolume = 50.f;

	// 탐험 맵
	constexpr float ExploreLeft = 0.f;
	constexpr float ExploreRight = 2880.f;
	constexpr float BenchSpawnX = 350.f;
	constexpr float CameraMinX = 640.f;
	constexpr float CameraMaxX = 2240.f;
	constexpr float GuideTextVisibleMaxX = 750.f;

	// 보스방 입구 (이 X 범위 안에서 E를 누르면 입장)
	constexpr float BossEntranceMinX = 2550.f;
	constexpr float BossEntranceMaxX = 2820.f;

	// 보스방
	constexpr float ArenaLeft = 180.f;
	constexpr float ArenaRight = 1130.f;
	constexpr float ArenaKnightStartX = 180.f;
	constexpr float HornetStartX = 950.f;

	// Shade
	constexpr float ShadeSpawnX = 2600.f;
	constexpr float ShadeSpawnY = 580.f;
	constexpr float ShadeAbsorbRange = 90.f;
	constexpr float NormalMaxSoul = 99.f;
	constexpr float ShadePenaltyMaxSoul = 66.f;

	// 패배 후 벤치로 돌아가기까지 걸리는 시간
	constexpr float DefeatDelay = 1.5f;

	// 클리어 보상
	const sf::Vector2f ClearGiftPosition(620.f, 590.f);
	constexpr float ClearGiftRadius = 20.f;
	constexpr float ClearGiftInteractRange = 50.f;
}

enum class GameState
{
	MainMenu,
	Bench,
	Corridor,
	BossEntrance,
	HornetDialogue,
	InBattle,
	Victory,
	Defeat,
	Clear
};

//=====================================================================
// 한 번 재생되고 끝나는 이펙트 (피격 이펙트 등)
// 애니메이션 + 텍스처 + 스프라이트 + 재생 여부를 한 묶음으로 관리한다.
//=====================================================================
struct OneShotEffect
{
	EffectEtcAnimation animation;
	sf::Texture texture;
	sf::Sprite sprite{ texture };
	bool isPlaying = false;

	void Load(const std::string& firstFramePath,
		const std::string& folderPath,
		const std::string& filePrefix,
		int frameCount);

	void Play(const sf::Vector2f& position);
	void Update(float deltaTime);
	void Draw(sf::RenderWindow& window) const;
};

class Game
{
public:
	// 리소스를 불러오고 창을 만든다. 필수 리소스가 없으면 false.
	bool Init();

	// 창이 닫힐 때까지 게임 루프를 돈다.
	void Run();

private:
	//==================== 업데이트 (상태별) ====================//
	void Update(float deltaTime);
	void UpdateExploration(float deltaTime);
	void UpdateShadeInExploration(float deltaTime, bool interactPressed);
	void UpdateMainMenu(float deltaTime);
	void UpdateDialogue(float deltaTime);
	void UpdateBattle(float deltaTime);
	void UpdateDefeat();
	void UpdateVictory(float deltaTime);
	void UpdateClear();

	//==================== 렌더링 (상태별) ====================//
	void Render();
	void RenderMainMenu();
	void RenderDialogue();
	void RenderBattle();
	void RenderVictory();
	void RenderClear();
	void RenderExploration();

	//==================== 상태 전환 / 공통 동작 ====================//
	void EnterBossRoom();
	void StartBossFight();
	void RespawnKnightAtBench();

	bool IsExploring() const;
	bool IsNearBossEntrance() const;
	bool IsNearDefeatedShade() const;

	//==================== 리소스 초기화 ====================//
	void SetupTexts();
	void SetupEffects();

private:
	sf::RenderWindow window;
	sf::View exploreView;
	sf::Clock frameClock;

	GameState gamestate = GameState::MainMenu;

	//==================== 게임 오브젝트 ====================//
	Knight knight{ 100.f, Config::GroundY };
	Hornet hornet{ Config::HornetStartX, Config::GroundY };
	BattleUI battleui;
	Shade shade{ Config::ShadeSpawnX, Config::ShadeSpawnY };

	//==================== 진행 상태 ====================//
	bool hasMetHornet = false;      // 첫 조우 대화를 이미 봤는가?
	bool shadeExists = false;
	bool pendingShadeSpawn = false; // 기사 부활 후 Shade를 생성할 예정인지
	bool wasInteractKeyDown = false;
	bool wasDialogueEnterDown = false;
	sf::Clock defeatClock;

	//==================== 음악 ====================//
	sf::Music titleMusic;
	sf::Music bossRoomMusic;
	sf::Music exploreMusic;
	sf::Music clearMusic;

	//==================== 배경 ====================//
	sf::Texture menuTitleTexture;
	sf::Sprite menuTitleSprite{ menuTitleTexture };

	MenuAnimation menuAnimation;
	sf::Texture menuBackgroundTexture;
	sf::Sprite menuBackgroundSprite{ menuBackgroundTexture };

	sf::Texture bossBackgroundTexture;
	sf::Sprite bossBackgroundSprite{ bossBackgroundTexture };

	sf::Texture explorationTexture;
	sf::Sprite explorationSprite{ explorationTexture };

	//==================== 폰트 / 텍스트 ====================//
	// 주의: Text는 Font를 참조하므로 Font가 Text보다 먼저 선언되어야 한다.
	sf::Font menuFont;
	sf::Font dialogueFont; // 현재는 로드만 하고 사용하지 않음

	sf::Text startText{ menuFont };

	// 탐험 맵 조작 안내
	sf::Text moveText{ menuFont };
	sf::Text jumpText{ menuFont };
	sf::Text attackText{ menuFont };
	sf::Text focusText{ menuFont };
	sf::Text attackUpDownText{ menuFont };

	// 보스방 입구 상호작용
	sf::Text inspectText{ menuFont };
	sf::Text inspectKeyText{ menuFont };

	// Shade 흡수
	sf::Text absorbText{ menuFont };
	sf::Text absorbKeyText{ menuFont };

	// 호넷 대화
	sf::Text hornetDialogueText{ menuFont };
	sf::Text dialogueGuideText{ menuFont };
	sf::Text hornetNameText{ menuFont };

	// 클리어 보상 / 클리어 화면
	sf::Text clearGiftInspectText{ menuFont };
	sf::Text clearGiftKeyText{ menuFont };
	sf::Text clearText{ menuFont };
	sf::Text defeatedText{ menuFont };
	sf::Text returnText{ menuFont };

	//==================== 대화 ====================//
	std::vector<sf::String> hornetDialogues;
	std::size_t dialogueIndex = 0;
	dialoguePhase currentDialoguePhase = popOut;

	EffectEtcAnimation dialoguePopOutAnimation;
	sf::Texture popOutTexture;
	sf::Sprite dialogueSprite{ popOutTexture };

	//==================== 이펙트 ====================//
	EffectEtcAnimation clearGiftAnimation;
	sf::Texture clearGiftTexture;
	sf::Sprite clearGiftSprite{ clearGiftTexture };

	OneShotEffect knightHitEffect;  // 기사가 맞았을 때
	OneShotEffect hornetHitEffect;  // 호넷/Shade가 맞았을 때
};
