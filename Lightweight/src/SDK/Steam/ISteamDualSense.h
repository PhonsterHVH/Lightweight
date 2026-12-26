/* SIE CONFIDENTIAL
 * $PSLibId$
 * Copyright (C) 2019 Sony Interactive Entertainment Inc.
 * All Rights Reserved.
 */


#ifndef _SCE_PAD_TRIGGER_EFFECT_H
#define _SCE_PAD_TRIGGER_EFFECT_H


#define SCE_PAD_TRIGGER_EFFECT_TRIGGER_MASK_L2			0x01
#define SCE_PAD_TRIGGER_EFFECT_TRIGGER_MASK_R2			0x02

#define SCE_PAD_TRIGGER_EFFECT_PARAM_INDEX_FOR_L2		0
#define SCE_PAD_TRIGGER_EFFECT_PARAM_INDEX_FOR_R2		1

#define SCE_PAD_TRIGGER_EFFECT_TRIGGER_NUM				2

 
#define SCE_PAD_TRIGGER_EFFECT_CONTROL_POINT_NUM		10

typedef enum ScePadTriggerEffectMode{
	SCE_PAD_TRIGGER_EFFECT_MODE_OFF,
	SCE_PAD_TRIGGER_EFFECT_MODE_FEEDBACK,
	SCE_PAD_TRIGGER_EFFECT_MODE_WEAPON,
	SCE_PAD_TRIGGER_EFFECT_MODE_VIBRATION,
	SCE_PAD_TRIGGER_EFFECT_MODE_MULTIPLE_POSITION_FEEDBACK,
	SCE_PAD_TRIGGER_EFFECT_MODE_SLOPE_FEEDBACK,
	SCE_PAD_TRIGGER_EFFECT_MODE_MULTIPLE_POSITION_VIBRATION,
} ScePadTriggerEffectMode;

 




typedef struct ScePadTriggerEffectOffParam{
	uint8_t padding[48];
} ScePadTriggerEffectOffParam;

 





typedef struct ScePadTriggerEffectFeedbackParam{
	uint8_t position;	 
	uint8_t strength;	 
	uint8_t padding[46];
} ScePadTriggerEffectFeedbackParam;

 




typedef struct ScePadTriggerEffectWeaponParam{
	uint8_t startPosition;	 
	uint8_t endPosition;	 
	uint8_t strength;		 
	uint8_t padding[45];
} ScePadTriggerEffectWeaponParam;

 




typedef struct ScePadTriggerEffectVibrationParam{
	uint8_t position;	 
	uint8_t amplitude;	 
	uint8_t frequency;	 
	uint8_t padding[45];
} ScePadTriggerEffectVibrationParam;

 





typedef struct ScePadTriggerEffectMultiplePositionFeedbackParam{
	uint8_t strength[SCE_PAD_TRIGGER_EFFECT_CONTROL_POINT_NUM];	 




	uint8_t padding[38];
} ScePadTriggerEffectMultiplePositionFeedbackParam;

 





typedef struct ScePadTriggerEffectSlopeFeedbackParam{

	uint8_t startPosition;	 
	uint8_t endPosition; 	 
	uint8_t startStrength;	 
	uint8_t endStrength;	 
	uint8_t padding[44];
} ScePadTriggerEffectSlopeFeedbackParam;

 





typedef struct ScePadTriggerEffectMultiplePositionVibrationParam{
	uint8_t frequency;												 
	uint8_t amplitude[SCE_PAD_TRIGGER_EFFECT_CONTROL_POINT_NUM];	 




	uint8_t padding[37];
} ScePadTriggerEffectMultiplePositionVibrationParam;

 



typedef union ScePadTriggerEffectCommandData{
	ScePadTriggerEffectOffParam							offParam;
	ScePadTriggerEffectFeedbackParam					feedbackParam;
	ScePadTriggerEffectWeaponParam						weaponParam;
	ScePadTriggerEffectVibrationParam					vibrationParam;
	ScePadTriggerEffectMultiplePositionFeedbackParam	multiplePositionFeedbackParam;
	ScePadTriggerEffectSlopeFeedbackParam				slopeFeedbackParam;
	ScePadTriggerEffectMultiplePositionVibrationParam	multiplePositionVibrationParam;
} ScePadTriggerEffectCommandData;

 



typedef struct ScePadTriggerEffectCommand{
	ScePadTriggerEffectMode mode;
	uint8_t padding[4];
	ScePadTriggerEffectCommandData commandData;
} ScePadTriggerEffectCommand;

 



typedef struct ScePadTriggerEffectParam{

	uint8_t triggerMask;		 



	uint8_t padding[7];

	ScePadTriggerEffectCommand command[SCE_PAD_TRIGGER_EFFECT_TRIGGER_NUM];	 


} ScePadTriggerEffectParam;

#if defined(__cplusplus) && __cplusplus >= 201103L
static_assert( sizeof( ScePadTriggerEffectParam ) == 120, "ScePadTriggerEffectParam has incorrect size" );
#endif

#endif  
