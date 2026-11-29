#ifndef CC_COMMANDS_H
#define CC_COMMANDS_H
#include "Core.h"
CC_BEGIN_HEADER

/* Executes actions in response to certain chat input
   Copyright 2014-2025 ClassiCube | Licensed under BSD-3
*/
struct IGameComponent;
extern struct IGameComponent Commands_Component;

extern cc_bool ForceHax_enabled;
extern cc_bool ESP_enabled;
extern cc_bool NoPush_enabled;
extern cc_bool Airjump_enabled;
extern cc_bool Airjump_SustainY_Enabled;
extern cc_bool Nametags_enabled;
extern cc_bool FastClimb_enabled;
extern cc_bool NoClickDelay_enabled;
extern cc_bool NoCamGravity_enabled;
extern cc_bool Strafe_enabled;
extern cc_bool NoReconnectDelay_enabled;
extern cc_bool AutoJump_enabled;
extern cc_bool NoPitchLimit_enabled;
extern cc_bool NoRender_enabled;
extern cc_bool NoRender_everything;
extern cc_bool NoSetBack_enabled;
extern cc_bool Scaffold_enabled;
extern cc_bool ServerInfo_enabled;
extern cc_bool AutoReconnect_enabled;
extern cc_bool AutoClicker_enabled;
extern cc_bool Blink_enabled;
extern cc_bool Freecam_enabled;
extern cc_bool CamNoClip_enabled;
extern cc_bool Airwalk_enabled;
extern cc_bool NoSlow_enabled;
extern cc_bool DontHoldThis_enabled;
extern cc_bool Parkour_enabled;
extern cc_bool Scaffold_Sustain;
extern cc_bool NoRotate_enabled;
extern cc_bool Spin_ServerSide;
extern cc_bool HeadFlip_enabled;
extern cc_bool Phase_enabled;
extern cc_bool Spin_enabled;
extern cc_bool Glide_enabled;
extern cc_bool NoKnockback_enabled;
extern cc_bool ForcePlace_enabled;
extern cc_bool ForceDelete_enabled;
// extern cc_bool AutoJump_always;
// extern cc_bool ArrayList_enabled;
extern int SustainY;
extern float Speed;
extern float StepHeight;
extern float Glide_Speed;
extern float Airjump_SustainY;

struct Spin {
	float YawSpeed;
	float PitchSpeed;
	float Yaw;
	float Pitch;
	cc_bool YawEnabled;
	cc_bool PitchEnabled;
};

extern struct Spin s;

cc_bool Commands_Execute(const cc_string* input);

/* This command is only available in singleplayer */
#define COMMAND_FLAG_SINGLEPLAYER_ONLY 0x01
/* args is passed as a single string instead of being split by spaces */
#define COMMAND_FLAG_UNSPLIT_ARGS 0x02

struct ChatCommand;
/* Represents a client-side command/action */
struct ChatCommand {
	const char* name;         /* Full name of this command */
	/* Function pointer for the actual action the command performs */
	void (*Execute)(const cc_string* args, int argsCount);
	cc_uint8 flags;           /* Flags for handling this command (see COMMAND_FLAG defines) */
	const char* help[5];      /* Messages to show when a player uses /help on this command */
	struct ChatCommand* next; /* Next command in linked-list of client commands */
};

/* Registers a client-side command, allowing it to be used with /client [cmd name] */
CC_API  void Commands_Register(      struct ChatCommand* cmd);
typedef void (*FP_Commands_Register)(struct ChatCommand* cmd);

/* Unregisters a previously registered client-side command. Pass the same
   struct ChatCommand* that was given to Commands_Register. Safe to call on
   a command that was never registered (no-op). */
CC_API  void Commands_Unregister(      struct ChatCommand* cmd);
typedef void (*FP_Commands_Unregister)(struct ChatCommand* cmd);

CC_END_HEADER
#endif
