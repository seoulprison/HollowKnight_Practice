#pragma once

#include <SFML/Audio.hpp>

using namespace sf;

class SoundManager
{

private: 
	//===========Knight Sound ============//

	SoundBuffer knightHitBuffer;
	Sound knightHitSound;

	SoundBuffer knightAttackBuffer1;
	Sound knightAttackSound1;

	SoundBuffer knightAttackBuffer2;
	Sound knightAttackSound2;

	SoundBuffer knightAttackBuffer3;
	Sound knightAttackSound3;

	SoundBuffer knightAttackBuffer4;
	Sound knightAttackSound4;

	SoundBuffer knightAttackBuffer5;
	Sound knightAttackSound5;

	SoundBuffer knightJumpBuffer;
	Sound knightJumpSound;

	SoundBuffer knightFocusBuffer;
	Sound knightFocusSound;

	//==========Hornet Sound============//
	SoundBuffer hornetBossFightStartBuffer;
	Sound hornetBossFightStartSound;

	SoundBuffer hornetDefeatBuffer;
	Sound hornetDefeatSound;

	SoundBuffer hornetDashBuffer;
	Sound hornetDashSound;

	SoundBuffer hornetBackStepBuffer1;
	Sound hornetBackStepSound1;

	SoundBuffer hornetBackStepBuffer2;
	Sound hornetBackStepSound2;

	SoundBuffer hornetStunBuffer1;
	Sound hornetStunSound1;

	SoundBuffer hornetStunBuffer2;
	Sound hornetStunSound2;

	SoundBuffer hornetStunBuffer3;
	Sound hornetStunSound3;

	SoundBuffer hornetYellBuffer1;
	Sound hornetYellSound1;

	SoundBuffer hornetYellBuffer2;
	Sound hornetYellSound2;

	SoundBuffer hornetYellBuffer3;
	Sound hornetYellSound3;

	SoundBuffer hornetYellBuffer4;
	Sound hornetYellSound4;

	SoundBuffer hornetYellBuffer5;
	Sound hornetYellSound5;

	SoundBuffer hornetYellBuffer6;
	Sound hornetYellSound6;

	SoundBuffer hornetYellBuffer7;
	Sound hornetYellSound7;

	SoundBuffer hornetNeedleThrowBuffer;
	Sound hornetNeedleThrowSound;

	SoundBuffer hornetHarpoonThreadBuffer;
	Sound hornetHarpoonThreadSound;

	SoundBuffer hornetJumpBuffer;
	Sound hornetJumpSound;

	SoundBuffer BossStunBuffer;
	Sound BossStunSound;

	SoundBuffer HornetDialogueBuffer1;
	Sound HornetDialogueSound1;

	SoundBuffer HornetDialogueBuffer2;
	Sound HornetDialogueSound2;

	SoundBuffer HornetDialogueBuffer3;
	Sound HornetDialogueSound3;

	SoundBuffer HornetDialogueBuffer4;
	Sound HornetDialogueSound4;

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