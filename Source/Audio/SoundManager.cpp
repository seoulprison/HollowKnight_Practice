#include "Audio/SoundManager.h"

SoundManager::SoundManager() :knightHitSound(knightHitBuffer), knightAttackSound1(knightAttackBuffer1), knightAttackSound2(knightAttackBuffer2)
, knightAttackSound3(knightAttackBuffer3), knightAttackSound4(knightAttackBuffer4), knightAttackSound5(knightAttackBuffer5), hornetBossFightStartSound(hornetBossFightStartBuffer),
hornetDefeatSound(hornetDefeatBuffer), hornetDashSound(hornetDashBuffer), hornetBackStepSound1(hornetBackStepBuffer1), hornetBackStepSound2(hornetBackStepBuffer2),
hornetStunSound1(hornetStunBuffer1), hornetStunSound2(hornetStunBuffer2), hornetStunSound3(hornetStunBuffer3), hornetYellSound1(hornetYellBuffer1), hornetYellSound2(hornetYellBuffer2),
hornetYellSound3(hornetYellBuffer3), hornetYellSound4(hornetYellBuffer4), hornetYellSound5(hornetYellBuffer5), hornetYellSound6(hornetYellBuffer6), hornetYellSound7(hornetYellBuffer7),
hornetNeedleThrowSound(hornetNeedleThrowBuffer), hornetHarpoonThreadSound(hornetHarpoonThreadBuffer), hornetJumpSound(hornetJumpBuffer), knightJumpSound(knightJumpBuffer), knightFocusSound(knightFocusBuffer),
BossStunSound(BossStunBuffer), HornetDialogueSound1(HornetDialogueBuffer1), HornetDialogueSound2(HornetDialogueBuffer2), HornetDialogueSound3(HornetDialogueBuffer3), HornetDialogueSound4(HornetDialogueBuffer4)
{
}  

bool SoundManager::Load()
{
    if(!knightHitBuffer.loadFromFile("Assets/Music/hero_damage.wav"))
    {
        return false;
    }
    knightHitSound.setBuffer(knightHitBuffer);

    if (!knightAttackBuffer1.loadFromFile("Assets/Music/sword_1.wav"))
    {
        return false;
    }
    knightAttackSound1.setBuffer(knightAttackBuffer1);

    if (!knightAttackBuffer2.loadFromFile("Assets/Music/sword_2.wav"))
    {
        return false;
    }
    knightAttackSound2.setBuffer(knightAttackBuffer2);

    if (!knightAttackBuffer3.loadFromFile("Assets/Music/sword_3.wav"))
    {
        return false;
    }
    knightAttackSound3.setBuffer(knightAttackBuffer3);

    if (!knightAttackBuffer4.loadFromFile("Assets/Music/sword_4.wav"))
    {
        return false;
    }
    knightAttackSound4.setBuffer(knightAttackBuffer4);

    if (!knightAttackBuffer5.loadFromFile("Assets/Music/sword_5.wav"))
    {
        return false;
    }
    knightAttackSound5.setBuffer(knightAttackBuffer5);

    if (!hornetBossFightStartBuffer.loadFromFile("Assets/Music/Hornet_Fight_Flourish_02.wav"))
    {
        return false;
    }

    if (!hornetDefeatBuffer.loadFromFile("Assets/Music/Hornet_Fight_Death_01.wav"))
    {
        return false;
    }

    if (!hornetDashBuffer.loadFromFile("Assets/Music/hornet_dash.wav"))
    {
        return false;
    }

    if (!hornetBackStepBuffer1.loadFromFile("Assets/Music/Hornet_Fight_Laugh_01.wav"))
    {
        return false;
    }

    if (!hornetBackStepBuffer2.loadFromFile("Assets/Music/Hornet_Fight_Laugh_02.wav"))
    {
        return false;
    }

    if (!hornetStunBuffer1.loadFromFile("Assets/Music/Hornet_Fight_Stun_01.wav"))
    {
        return false;
    }

    if (!hornetStunBuffer2.loadFromFile("Assets/Music/Hornet_Fight_Stun_02.wav"))
    {
        return false;
    }

    if (!hornetStunBuffer3.loadFromFile("Assets/Music/Hornet_Fight_Stun_03.wav"))
    {
        return false;
    }

    if (!hornetYellBuffer1.loadFromFile("Assets/Music/Hornet_Fight_Yell_03.wav"))
    {
        return false;
    }

    if (!hornetYellBuffer2.loadFromFile("Assets/Music/Hornet_Fight_Yell_04.wav"))
    {
        return false;
    }

    if (!hornetYellBuffer3.loadFromFile("Assets/Music/Hornet_Fight_Yell_05.wav"))
    {
        return false;
    }

    if (!hornetYellBuffer4.loadFromFile("Assets/Music/Hornet_Fight_Yell_06.wav"))
    {
        return false;
    }

    if (!hornetYellBuffer5.loadFromFile("Assets/Music/Hornet_Fight_Yell_07.wav"))
    {
        return false;
    }

    if (!hornetYellBuffer6.loadFromFile("Assets/Music/Hornet_Fight_Yell_08.wav"))
    {
        return false;
    }

    if (!hornetYellBuffer7.loadFromFile("Assets/Music/Hornet_Fight_Yell_09.wav"))
    {
        return false;
    }

    if (!hornetNeedleThrowBuffer.loadFromFile("Assets/Music/hornet_needle_thow_spin.wav"))
    {
        return false;
    }

    if (!hornetHarpoonThreadBuffer.loadFromFile("Assets/Music/hornet_needle_thow.wav"))
    {
        return false;
    }

    if (!hornetJumpBuffer.loadFromFile("Assets/Music/hornet_jump.wav"))
    {
        return false;
    }

    if (!knightJumpBuffer.loadFromFile("Assets/Music/hero_jump.wav"))
    {
        return false;
    }

    if (!knightFocusBuffer.loadFromFile("Assets/Music/focus_health_heal.wav"))
    {
        return false;
    }

    if (!BossStunBuffer.loadFromFile("Assets/Music/boss_stun.wav"))
    {
        return false;
    }

    if (!HornetDialogueBuffer1.loadFromFile("Assets/Music/Hornet_Dialogue_Generic_02.wav"))
    {
        return false;
    }

    if (!HornetDialogueBuffer2.loadFromFile("Assets/Music/Hornet_Dialogue_Generic_03.wav"))
    {
        return false;
    }

    if (!HornetDialogueBuffer3.loadFromFile("Assets/Music/Hornet_Dialogue_Generic_04.wav"))
    {
        return false;
    }

    if (!HornetDialogueBuffer4.loadFromFile("Assets/Music/Hornet_Dialogue_Generic_05.wav"))
    {
        return false;
    }

    return true;
}

void SoundManager::PlayKnightHit()
{
    knightHitSound.play();
}

void SoundManager::PlayKnightAttack1()
{
    knightAttackSound1.play();
}

void SoundManager::PlayKnightAttack2()
{
    knightAttackSound2.play();
}

void SoundManager::PlayKnightAttack3()
{
    knightAttackSound3.play();
}

void SoundManager::PlayKnightAttack4()
{
    knightAttackSound4.play();
}

void SoundManager::PlayKnightAttack5()
{
    knightAttackSound5.play();
}

void SoundManager::PlayKnightJump()
{
    knightJumpSound.play();
}

void SoundManager::PlayKnightFocus()
{
    knightFocusSound.play();
}

void SoundManager::PlayHornetBossFightStart()
{
    hornetBossFightStartSound.play();
}

void SoundManager::PlayHornetDefeat()
{
    hornetDefeatSound.play();
}

void SoundManager::PlayHornetDash()
{
    hornetDashSound.play();
}

void SoundManager::PlayHornetBackStep1()
{
    hornetBackStepSound1.play();
}

void SoundManager::PlayHornetBackStep2()
{
    hornetBackStepSound2.play();
}

void SoundManager::PlayHornetStun1()
{
    hornetStunSound1.play();
}

void SoundManager::PlayHornetStun2()
{
    hornetStunSound2.play();
}

void SoundManager::PlayHornetStun3()
{
    hornetStunSound3.play();
}

void SoundManager::PlayHornetYell1()
{
    hornetYellSound1.play();
}

void SoundManager::PlayHornetYell2()
{
    hornetYellSound2.play();
}

void SoundManager::PlayHornetYell3()
{
    hornetYellSound3.play();
}

void SoundManager::PlayHornetYell4()
{
    hornetYellSound4.play();
}

void SoundManager::PlayHornetYell5()
{
    hornetYellSound5.play();
}

void SoundManager::PlayHornetYell6()
{
    hornetYellSound6.play();
}

void SoundManager::PlayHornetYell7()
{
    hornetYellSound7.play();
}

void SoundManager::PlayHornetNeedle()
{
    hornetNeedleThrowSound.play();
}

void SoundManager::PlayHornetHarpoon()
{
    hornetHarpoonThreadSound.play();
}

void SoundManager::PlayHornetJump()
{
    hornetJumpSound.play();
}

void SoundManager::PlayHornetDialogue1()
{
    HornetDialogueSound1.play();
}

void SoundManager::PlayHornetDialogue2()
{
    HornetDialogueSound2.play();
}

void SoundManager::PlayHornetDialogue3()
{
    HornetDialogueSound3.play();
}

void SoundManager::PlayHornetDialogue4()
{
    HornetDialogueSound4.play();
}

void SoundManager::PlayHornetDialogue(int index)
{
    switch (index)
    {
    case 0:
        PlayHornetDialogue1();
        break;

    case 1:
        PlayHornetDialogue2();
        break;

    case 2:
        PlayHornetDialogue3();
        break;

    case 3:
        PlayHornetDialogue4();
        break;
    }
}

void SoundManager::PlayBossStun()
{
    BossStunSound.play();
}

SoundManager& GetSoundManager()
{
    static SoundManager soundmanager;

    return soundmanager;
}
