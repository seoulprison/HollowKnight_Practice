#pragma once

#include <SFML/Audio.hpp>

class SoundManager
{

private: 
	//===========Knight Sound ============//

	sf::SoundBuffer knightHitBuffer;
	sf::Sound knightHitSound;

	sf::SoundBuffer knightAttackBuffer1;
	sf::Sound knightAttackSound1;

	sf::SoundBuffer knightAttackBuffer2;
	sf::Sound knightAttackSound2;

	sf::SoundBuffer knightAttackBuffer3;
	sf::Sound knightAttackSound3;

	sf::SoundBuffer knightAttackBuffer4;
	sf::Sound knightAttackSound4;

	sf::SoundBuffer knightAttackBuffer5;
	sf::Sound knightAttackSound5;

	sf::SoundBuffer knightJumpBuffer;
	sf::Sound knightJumpSound;

	sf::SoundBuffer knightFocusBuffer;
	sf::Sound knightFocusSound;

	//==========Hornet Sound============//
	sf::SoundBuffer hornetBossFightStartBuffer;
	sf::Sound hornetBossFightStartSound;

	sf::SoundBuffer hornetDefeatBuffer;
	sf::Sound hornetDefeatSound;

	sf::SoundBuffer hornetDashBuffer;
	sf::Sound hornetDashSound;

	sf::SoundBuffer hornetBackStepBuffer1;
	sf::Sound hornetBackStepSound1;

	sf::SoundBuffer hornetBackStepBuffer2;
	sf::Sound hornetBackStepSound2;

	sf::SoundBuffer hornetStunBuffer1;
	sf::Sound hornetStunSound1;

	sf::SoundBuffer hornetStunBuffer2;
	sf::Sound hornetStunSound2;

	sf::SoundBuffer hornetStunBuffer3;
	sf::Sound hornetStunSound3;

	sf::SoundBuffer hornetYellBuffer1;
	sf::Sound hornetYellSound1;

	sf::SoundBuffer hornetYellBuffer2;
	sf::Sound hornetYellSound2;

	sf::SoundBuffer hornetYellBuffer3;
	sf::Sound hornetYellSound3;

	sf::SoundBuffer hornetYellBuffer4;
	sf::Sound hornetYellSound4;

	sf::SoundBuffer hornetYellBuffer5;
	sf::Sound hornetYellSound5;

	sf::SoundBuffer hornetYellBuffer6;
	sf::Sound hornetYellSound6;

	sf::SoundBuffer hornetYellBuffer7;
	sf::Sound hornetYellSound7;

	sf::SoundBuffer hornetNeedleThrowBuffer;
	sf::Sound hornetNeedleThrowSound;

	sf::SoundBuffer hornetHarpoonThreadBuffer;
	sf::Sound hornetHarpoonThreadSound;

	sf::SoundBuffer hornetJumpBuffer;
	sf::Sound hornetJumpSound;

	sf::SoundBuffer BossStunBuffer;
	sf::Sound BossStunSound;

	sf::SoundBuffer HornetDialogueBuffer1;
	sf::Sound HornetDialogueSound1;

	sf::SoundBuffer HornetDialogueBuffer2;
	sf::Sound HornetDialogueSound2;

	sf::SoundBuffer HornetDialogueBuffer3;
	sf::Sound HornetDialogueSound3;

	sf::SoundBuffer HornetDialogueBuffer4;
	sf::Sound HornetDialogueSound4;

public:
	SoundManager();
	

	bool Load();
	void PlayKnightHit();
	void PlayKnightAttack1();
	void PlayKnightAttack2();
	void PlayKnightAttack3();
	void PlayKnightAttack4();
	void PlayKnightAttack5();
	void PlayKnightJump();
	void PlayKnightFocus();

	void PlayHornetBossFightStart();
	void PlayHornetDefeat();
	void PlayHornetDash();
	void PlayHornetBackStep1();
	void PlayHornetBackStep2();
	void PlayHornetStun1();
	void PlayHornetStun2();
	void PlayHornetStun3();
	void PlayHornetYell1();
	void PlayHornetYell2();
	void PlayHornetYell3();
	void PlayHornetYell4();
	void PlayHornetYell5();
	void PlayHornetYell6();
	void PlayHornetYell7();
	void PlayHornetNeedle();
	void PlayHornetHarpoon();
	void PlayHornetJump();
	void PlayHornetDialogue1();
	void PlayHornetDialogue2();
	void PlayHornetDialogue3();
	void PlayHornetDialogue4();

	void PlayHornetDialogue(int index);
	
	void PlayBossStun();
};

SoundManager& GetSoundManager();