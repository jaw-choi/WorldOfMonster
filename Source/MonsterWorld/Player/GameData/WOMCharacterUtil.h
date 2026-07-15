#pragma once

#include "CoreMinimal.h"
#include "WOMCharacterUtil.generated.h"

// 플레이어 스켈레탈 메시 소켓
#define GS_MAINWEAPON_SOCKET TEXT("hand_rGSSocket")
#define SS_MAINWEAPON_SOCKET TEXT("hand_rSSSocket")
#define BOW_MAINWEAPON_SOCKET TEXT("hand_lBowSocket")
#define BOW_QUIVER_SOCKET TEXT("spine_02Socket")
#define BOW_ARROW_SOCKET TEXT("hand_rArrowSocket")
#define SUB_WEAPON_SOCKET TEXT("hand_lSSSocket")

#define SHIELD_PARRY_SOCKET TEXT("ParryPoint")

// 플레이어 피격 몽타주 섹션
#define CHARACTER_AM_SECTION_HIT_BACKWARD TEXT("Hit_B")
#define CHARACTER_AM_SECTION_HIT_FORWARD TEXT("Hit_F")
#define CHARACTER_AM_SECTION_HIT_LEFT TEXT("Hit_L")
#define CHARACTER_AM_SECTION_HIT_RIGHT TEXT("Hit_R")
#define CHARACTER_AM_SECTION_GUARD_HIT TEXT("GuardHit")
#define CHARACTER_AM_SECTION_GUARD_LOOP TEXT("GuardLoop")

// 플레이어 스탯 관련
#define CHARACTER_MAX_DEFENSE 100.0f


// 스탯 테이블의 CSV 인덱스로 관리하기 위한 열거형 선언
UENUM()
enum class EWOMCharacterType : uint8
{
    GreatSword = 0,
    Bow,
    SwordShield,
    Max
};

// 플레이어 스탯 복구 및 세이브 관리를 위한 열거형 선언
UENUM()
enum class EWOMCharacterRestoreState : uint8
{
    None = 0,
    Respawn,
    MoveLevel
};

// 플레이어의 공격 입력 타입 정의
UENUM(BlueprintType)
enum class EAttackInputType : uint8
{
    None,
    
    LeftPressed,
    LeftReleased,
    
    RightPressed,
    RightReleased,
    
    CtrlPressed,
    CtrlReleased,
    
    CtrlLeftPressed,
    
    SpaceBarPressed,
    
    ParrySuccess,
    GuardSuccess,
    
    ReturnToGuard
};

// 퀘스트 상태 열거형
UENUM(BlueprintType)
enum class EQuestState : uint8
{
    NotStarted,
    InProgress,
    ObjectiveMet
};


namespace WOMComboUIHelper
{
    FORCEINLINE FString GetStateUIName(const FString& StateID, EWOMCharacterType WeaponType)
    {
        switch (WeaponType)
        {
            case EWOMCharacterType::GreatSword:
                {
                    if (StateID == TEXT("State_Casting1")||StateID == TEXT("State_Casting2")||StateID == TEXT("State_Casting3")) return TEXT("모으기");
                    if (StateID == TEXT("State_Attack1")) return TEXT("모아베기");
                    if (StateID == TEXT("State_Attack2")) return TEXT("강 모아베기");
                    if (StateID == TEXT("State_Attack3")) return TEXT("참 모아베기");
                    if (StateID == TEXT("State_Tackle1")||StateID == TEXT("State_Tackle2")) return TEXT("태클");
                    if (StateID == TEXT("State_RAttack1")) return TEXT("베어 올리기");
                    if (StateID == TEXT("State_RAttack2")) return TEXT("회전 베기");
                    break;
                }
            
            case EWOMCharacterType::Bow:
                {
                    if (StateID == TEXT("Idle")) return TEXT("조준 해제");
                    if (StateID == TEXT("State_Aim")) return TEXT("조준");
                    if (StateID == TEXT("State_Casting")) return TEXT("모으기");
                    if (StateID == TEXT("State_Attack1")) return TEXT("사격");
                    if (StateID == TEXT("State_Attack2")) return TEXT("일제 사격");
                    if (StateID == TEXT("State_Attack3_1")||StateID == TEXT("State_Attack3_2")) return TEXT("용화살");
                    if (StateID == TEXT("State_Dash")) return TEXT("대시");
                    
                    break;
                }
            case EWOMCharacterType::SwordShield:
                {
                    if (StateID == TEXT("State_R")||StateID == TEXT("State_R_R")||StateID == TEXT("State_R_R_R")) return TEXT("전진베기");
                    if (StateID == TEXT("State_L")) return TEXT("베기 1");
                    if (StateID == TEXT("State_L_L")) return TEXT("베기 2");
                    if (StateID == TEXT("State_R_R_R_R")) return TEXT("점프 베기");
                    if (StateID == TEXT("State_L_L_R")) return TEXT("회전 베기");
                    if (StateID == TEXT("State_L_L_L")) return TEXT("베기 3");
                    if (StateID == TEXT("State_L_L_L_L")) return TEXT("베기 4");
                    if (StateID == TEXT("State_L_L_L_L_L")) return TEXT("베어 가르기");
                    if (StateID == TEXT("State_Guard")) return TEXT("가드");
                    if (StateID == TEXT("State_GuardRelease")) return TEXT("가드 풀기");
                    break;
                }
            default:
                break;
        }
        return StateID;
    }
    
    FORCEINLINE TSoftObjectPtr<UTexture2D> GetInputIcon(const EAttackInputType& InputType)
    {
        FString IconPath = TEXT("");

        if (InputType == EAttackInputType::LeftPressed || InputType == EAttackInputType::LeftReleased)
            IconPath = TEXT("/Game/Player/UI/Images/ComboIcon/마우스_좌클릭-removebg-preview.마우스_좌클릭-removebg-preview");
        
        else if (InputType == EAttackInputType::RightPressed || InputType == EAttackInputType::RightReleased)
            IconPath = TEXT("/Game/Player/UI/Images/ComboIcon/마우스_우클릭-removebg-preview.마우스_우클릭-removebg-preview");
        
        else if (InputType == EAttackInputType::CtrlPressed||InputType == EAttackInputType::CtrlReleased)
            IconPath = TEXT("/Game/Player/UI/Images/ComboIcon/컨트롤키-removebg-preview.컨트롤키-removebg-preview");
        
        else if (InputType ==EAttackInputType::CtrlLeftPressed)
            IconPath = TEXT("/Game/Player/UI/Images/ComboIcon/컨트롤_좌클릭-removebg-preview.컨트롤_좌클릭-removebg-preview");
        
        else if (InputType ==EAttackInputType::SpaceBarPressed)
            IconPath = TEXT("/Game/Player/UI/Images/ComboIcon/스페이스바-removebg-preview.스페이스바-removebg-preview");
        

        if (IconPath.IsEmpty()) return nullptr;
        return TSoftObjectPtr<UTexture2D>(FSoftObjectPath(IconPath));
    }
    
}
