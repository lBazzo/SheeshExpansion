.set LOCALID_ECRUTEAK_GRAMPS, 4
.set LOCALID_ECRUTEK_SILVER, 33
.set LOCALID_ECRUTEAK_TRAPPING_TUTOR, 35
.set LOCALID_ECRUTEAK_DRAGONAIR, 34
.set LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, 37
.set LOCALID_MAHOGANY_MURKROW, 36

EcruteakCity_hns_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EcruteakCity_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SetTimeEncounters
	.byte 0

EcruteakCity_OnTransition::
	callnative SetTimeBasedEncounters
	call_if_set FLAG_LIGHTHOUSE_TOO_DARK, EcruteakCity_MapScript_UnsetLighthouseTooDarkFlag
	end

EcruteakCity_MapScript_UnsetLighthouseTooDarkFlag::
	clearflag FLAG_LIGHTHOUSE_TOO_DARK
	return

EcruteakCity_Test_Lugia::
	setvar VAR_LUGIA_OR_HOOH, 1
	end
EcruteakCity_Test_League::
	setvar VAR_COMPLETED_HO_OH, 4
	setvar VAR_COMPLETED_LUGIA, 4
	end


EcruteakCity_EventScript_Trigger::
	@flagheap
	clearflag FLAG_RELEASED_BEASTS
	clearflag FLAG_AMPHAROS_HEALED
	clearflag FLAG_HIDE_ECRUTEAK_BILL
	clearflag FLAG_DEFEATED_HO_OH
	clearflag FLAG_CAUGHT_HO_OH
	clearflag FLAG_DEFEATED_LUGIA
	clearflag FLAG_CAUGHT_LUGIA
	clearflag FLAG_HIDE_ECRUTEAK_ROCKET
	clearflag FLAG_HIDE_BURNED_TOWER_NPCS  
	clearflag FLAG_HIDE_BURNED_TOWER_BEASTS
	clearflag FLAG_HIDE_BURNED_TOWER_B1F_EUSINE
	clearflag FLAG_HIDE_ECRUTEAK_CITY_SAGE
	clearflag FLAG_CAUGHT_ENTEI
	clearflag FLAG_CAUGHT_RAIKOU
	clearflag FLAG_GOT_TM_SNATCH
	clearflag FLAG_HIDE_ROUTE42_SUICUNE
	clearflag FLAG_GOT_TYROGUE
	clearflag FLAG_BEAT_KIYO
	clearflag FLAG_ENABLE_BAOBA_MATCH_CALL
	clearflag FLAG_HIDE_ECRUTEAK_CITY_THEATER_NPCS
	clearflag FLAG_HIDE_ECRUTEAK_CITY_THEATER_ZUKI
	clearflag FLAG_HIDE_TINTOWER_GUARD
	clearflag FLAG_HIDE_WHIRL_ISLANDS_TENTACRUEL
	clearflag FLAG_HIDE_LUGIA
	clearflag FLAG_HIDE_HO_OH
	clearflag FLAG_HIDE_ROUTE42_TEAPARTY
	clearflag FLAG_HIDE_ECRUTEAK_CITY_BURNEDTOWERYOUNGSTER
	clearflag FLAG_GOT_UTILITY_UMBRELLA
	clearflag FLAG_GOT_LAGGING_TAIL_AND_IRON_BALL

	setflag FLAG_VISITED_ECRUTEAK_CITY
	setflag FLAG_HIDE_ROUTE42_EUSINE
	setflag FLAG_HIDE_BLACKBELT_AND_KINGAMBIT

	setflag FLAG_HIDE_TIN_TOWER_KIMONO_GIRLS
	setflag FLAG_HIDE_WHIRL_ISLANDS_KIMONO_GIRLS
	setflag FLAG_HIDE_ECRUTEAK_CITY_THEATER_KIMONOS
	setflag FLAG_HIDE_ROUTE39_SHADOW
	setflag FLAG_HIDE_ECRUTEAK_SILVER
	setvar VAR_COMPLETED_HO_OH, 0
	setvar VAR_COMPLETED_LUGIA, 0
	setvar VAR_ECRUTEAK_CITY_THEATER, 0 
	setvar VAR_ECRUTEAK_CITY_STATE, 1
	end

EcruteakCity_Trigger_Silver::
	lockall
	opendoor 39, 40
	waitdooranim
	delay 10
	clearflag FLAG_HIDE_ECRUTEAK_SILVER
	addobject LOCALID_ECRUTEK_SILVER
	playbgm MUS_HG_ENCOUNTER_RIVAL, TRUE
	playse SE_BANG
	applymovement LOCALID_ECRUTEK_SILVER, EcruteakCity_Movement_Silver1
	applymovement OBJ_EVENT_ID_PLAYER, EcruteakCity_Movement_Silver1
	message EcruteakCity_Text_Silver1
	
	waitmovement OBJ_EVENT_ID_PLAYER
	waitmovement LOCALID_ECRUTEK_SILVER
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	closedoor 39, 40
	waitdooranim
	msgbox EcruteakCity_Text_Silver2, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_ECRUTEK_SILVER, Common_Movement_ExclamationMark
	delay 60
	turnobject LOCALID_ECRUTEK_SILVER, DIR_SOUTH
	msgbox EcruteakCity_Text_Silver3, MSGBOX_DEFAULT
	closemessage

	applymovement LOCALID_ECRUTEK_SILVER, EcruteakCity_Movement_Silver2
	waitmovement LOCALID_ECRUTEK_SILVER


	setflag FLAG_HIDE_ECRUTEAK_SILVER
	removeobject LOCALID_ECRUTEK_SILVER
	fadedefaultbgm

	setvar VAR_ECRUTEAK_CITY_THEATER, 5
	releaseall
	end

EcruteakCity_Movement_Silver1:
	delay_16
	lock_facing_direction
	walk_down
	unlock_facing_direction
	step_end

EcruteakCity_Movement_Silver2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

EcruteakCity_Text_Silver1:
	.string "THUD!!$"

EcruteakCity_Text_Silver2:
	.string "Silver: How...? How is this\n"
	.string "possible? How can I lose to mere\l"
	.string "Kimono girls...?$"

EcruteakCity_Text_Silver3:
	.string "Silver: You were watching me,\n"
	.string "{PLAYER}...\p"
	.string "Yeah, that's right!\p"
	.string "I never thought defeating five\n"
	.string "Kimono girls would be so hard...\p"
	.string "I got beaten to a pulp...\p"
	.string "...\p"
	.string "You must have come here for the\n"
	.string "same reason, right?\p"
	.string "Don't get cocky just because you\n"
	.string "defeated Team Rocket!\p"
	.string "These Kimono girls are insanely\n"
	.string "strong.\p"
	.string "See if you can defeat them.\p"
	.string "But I'm not going back, I don't\n"
	.string "want to see you win.$"

EcruteakCity_EventScript_Gramps::
	lock
	faceplayer
	msgbox EcruteakCity_Text_Gramps1, MSGBOX_DEFAULT
	closemessage
	release
	end
		
EcruteakCity_EventScript_Lass::
	lock
	faceplayer
	msgbox EcruteakCity_Text_Lass1, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_RELEASED_BEASTS, EcruteakCity_EventScript_Girl2
	msgbox EcruteakCity_Text_Lass2, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_EventScript_Girl2::
	msgbox EcruteakCity_Text_Lass2_ReleasedBeasts, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_EventScrip_Man::
	lock
	faceplayer
	goto_if_set FLAG_AMPHAROS_HEALED, EcruteakCity_EventScrip_Man2
	msgbox EcruteakCity_Text_Fisher, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_EventScrip_Man2::
	msgbox EcruteakCity_Text_Fisher_JasmineReturned, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_EventScript_Youngster::
	lock
	faceplayer
	msgbox EcruteakCity_Text_Youngster, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_EventScript_SageRight::
	lock
	faceplayer
	msgbox EcruteakCity_Text_Gramps2, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_EventScript_SageTower::
	lock
	faceplayer
	msgbox EcruteakCity_Text_Gramps3, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_EventScript_SageGym::
	lock
	faceplayer
	msgbox EcruteakCity_Text_SageGym, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_EventScript_BurnedTowerYoungster::
	lock
	faceplayer
	msgbox EcruteakCity_Text_BurnedTowerYoungster, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_EventScript_TheaterSign::
	lock
	msgbox EcruteakCity_Text_DanceTheaterSign, MSGBOX_SIGN
	closemessage
	release
	end	

EcruteakCity_EventScript_OfficeSign::
	lock
	msgbox EcruteakCity_Text_OfficeSign, MSGBOX_SIGN
	closemessage
	release
	end	

EcruteakCity_EventScript_BurnedSign::
	lock
	msgbox EcruteakCity_Text_BurnedTowerSign, MSGBOX_SIGN
	closemessage
	release
	end	

EcruteakCity_EventScript_CitySign::
	lock
	msgbox EcruteakCity_Text_Sign, MSGBOX_SIGN
	closemessage
	release
	end	

EcruteakCity_EventScript_GymSign::
	lock
	msgbox EcruteakCity_Text_GymSign, MSGBOX_SIGN
	closemessage
	release
	end

EcruteakCity_EventScript_Eevee::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_EEVEE, CRY_MODE_NORMAL
	msgbox EcruteakCity_Text_Eevee, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EcruteakCity_EventScript_Vulpix::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_VULPIX, CRY_MODE_NORMAL
	msgbox EcruteakCity_Text_Vulpix, MSGBOX_DEFAULT
	waitmoncry
	release
	end

EcruteakCity_EventScript_Item_WhiteHerb::
	finditem ITEM_WHITE_HERB
	end

EcruteakCity_Text_Eevee:
	.string "Eevee: Veee!$"

EcruteakCity_Text_Vulpix:
	.string "Vulpix: Vullll Pix!$"


EcruteakCity_Text_UnusedMissingDaughter:
	.string "Oh, no. Oh, no…\p"
	.string "My daughter is missing.\p"
	.string "No… She couldn't have gone to the\n"
	.string "Burned Tower.\p"
	.string "I told her not to go near it…\p"
	.string "People seem to disappear there…\p"
	.string "Oh, what should I do…?$"

EcruteakCity_Text_Gramps1:
	.string "Ecruteak used to have two towers:\n"
	.string "one each in the east and west.$"

EcruteakCity_Text_Gramps2:
	.string "Ah, child. Have you learned to\n"
	.string "dance like the Kimono girls?\p"
	.string "If you go to their Dance Theater,\n"
	.string "an odd old man will give you\l"
	.string "something nice, I hear.$"

EcruteakCity_Text_Lass1:
	.string "I'm going to practice at the Dance\n"
	.string "Theater. Care to join me?$"

EcruteakCity_Text_Lass2:
	.string "The tower that used to be here…\p"
	.string "My grandma told me it used to be\n"
	.string "much taller.\p"
	.string "I hear there are ghosts in it now.$"

EcruteakCity_Text_Lass2_ReleasedBeasts:
	.string "Three big Pokémon ran off in different\n"
	.string "directions. What were they?$"

EcruteakCity_Text_Fisher:
	.string "I heard a rumor about Olivine\n"
	.string "Lighthouse.\p"
	.string "The Pokémon that serves as the\n"
	.string "beacon fell ill. Sounds like they\l"
	.string "are in trouble.$"

EcruteakCity_Text_Fisher_JasmineReturned:
	.string "The Pokémon at Olivine Lighthouse\n"
	.string "has been cured.\p"
	.string "Boats can safely sail out to sea at\n"
	.string "night again.$"

EcruteakCity_Text_Youngster:
	.string "I hear Pokémon are rampaging at the\n"
	.string "Lake of Rage. I'd like to see that.$"

EcruteakCity_Text_Gramps3:
	.string "In the distant past…\p"
	.string "This tower burned in a fire. Three\n"
	.string "nameless Pokémon perished in it.\p"
	.string "A rainbow-colored Pokémon descended\n"
	.string "from the sky and resurrected them…\p"
	.string "It's a legend that has been passed\n"
	.string "down by Ecruteak Gym Leaders.\p"
	.string "Me?\p"
	.string "I was a trainer way back when.\n"
	.string "Hohoho!$"

EcruteakCity_Text_SageGym:
	.string "Gym Leader Erika is not here right\n"
	.string "now. She will be back shortly.\p"
	.string "While you wait, why not pay a visit to\n"
	.string "the Ecruteak Dance Theater or the\l"
	.string "Burned Tower?$"

EcruteakCity_Text_BurnedTowerYoungster:
	.string "What should I do?\p"
	.string "I was supposed to meet my big sister\n"
	.string "here and we'd explore Burned Tower\l"
	.string "together, but she hasn't shown up yet.\p"
	.string "I'd go to Ecruteak Dance Theater and\n"
	.string "find her myself, what with me being all\p"
	.string "grown up and everything, but I saw one\n"
	.string "of those shady Team Rocket guys go in\l"
	.string "first...\p"
	.string "N-not that I'm scared or anything!\p"
	.string "It's just... she told me not to go near\n"
	.string "those guys, so I don't want to make her\l"
	.string "mad.\p"
	.string "Could you go and look for her instead?\n"
	.string "Pretty please...?$"

EcruteakCity_Text_Sign:
	.string "Ecruteak City\n"
	.string "A Historical City\p"
	.string "Where the Past Meets the Present$"

EcruteakCity_Text_TinTowerSign:
	.string "Tin Tower\p"
	.string "A legendary Pokémon is said to\n"
	.string "roost here.$"

EcruteakCity_Text_OfficeSign:
	.string "Barrier Station to Tin Tower\p"
	.string "No Tresspassing by the Unworthy.$"

EcruteakCity_Text_GymSign:
	.string "Ecruteak City Pokémon Gym\p"
	.string "Leader: Erika\l"
	.string "The Nature-Loving Princess$"

EcruteakCity_Text_DanceTheaterSign:
	.string "Ecruteak Dance Theater$"

EcruteakCity_Text_BurnedTowerSign:
	.string "Burned Tower\p"
	.string "It was destroyed by a mysterious\n"
	.string "fire.\p"
	.string "Please stay away, as it is unsafe.$"









@TRAPPING TUTOR 
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

EcruteakCity_EventScript_Dragonair::
	lock
	faceplayer
	playmoncry SPECIES_DRAGONAIR, CRY_MODE_NORMAL
	msgbox EcruteakCity_Text_Dragonair, MSGBOX_DEFAULT
	waitmoncry
	applymovement LOCALID_ECRUTEAK_DRAGONAIR, Common_Movement_FaceDown
	waitmovement 0
	closemessage
	release
	end

EcruteakCity_Text_Dragonair:
	.string "Dragonair: PeeWooooo!$"

EcruteakCity_EventScript_TrappingTutor::
	lock
	faceplayer
	msgbox EcruteakCity_Text_TrappingTutorLetMeTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EcruteakCity_EventScript_TrappingTutorDeclined
	msgbox EcruteakCity_Text_TrappingTutorWhichMove, MSGBOX_DEFAULT
	waitmessage
	setvar VAR_0x8004, SCROLL_MULTI_TRAPPING_TUTOR
	special ShowScrollableMultichoice
	waitstate
	switch VAR_RESULT
	case 0, EcruteakCity_EventScript_TrappingTutorFireSpin
	case 1, EcruteakCity_EventScript_TrappingTutorWhirlpool
	case 2, EcruteakCity_EventScript_TrappingTutorSandTomb
	case 3, EcruteakCity_EventScript_TrappingTutorSnapTrap
	case 4, EcruteakCity_EventScript_TrappingTutorWrap
	case 5, EcruteakCity_EventScript_TrappingTutorInfestation
	case 6, EcruteakCity_EventScript_TrappingTutorDeclined
	case MULTI_B_PRESSED, EcruteakCity_EventScript_TrappingTutorDeclined
	end

EcruteakCity_EventScript_TrappingTutorFireSpin::
	msgbox EcruteakCity_Text_TrappingTutorFireSpinWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_FIRE_SPIN
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, EcruteakCity_EventScript_TrappingTutorDeclined
	applymovement LOCALID_ECRUTEAK_TRAPPING_TUTOR, Common_Movement_FaceRight
	msgbox EcruteakCity_Text_TrappingTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ECRUTEAK_TRAPPING_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 34, EcruteakCity_EventScript_TrappingTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 33, EcruteakCity_EventScript_TrappingTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_ECRUTEAK_CITY_TRAPPING_TUTOR, EcruteakCity_EventScript_TrappingTutorFriend
	msgbox EcruteakCity_Text_TrappingTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_ECRUTEAK_CITY_TRAPPING_TUTOR
	closemessage
	release
	end

EcruteakCity_EventScript_TrappingTutorWhirlpool::
	msgbox EcruteakCity_Text_TrappingTutorWhirlpoolWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_WHIRLPOOL
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, EcruteakCity_EventScript_TrappingTutorDeclined
	applymovement LOCALID_ECRUTEAK_TRAPPING_TUTOR, Common_Movement_FaceRight
	msgbox EcruteakCity_Text_TrappingTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ECRUTEAK_TRAPPING_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 34, EcruteakCity_EventScript_TrappingTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 33, EcruteakCity_EventScript_TrappingTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_ECRUTEAK_CITY_TRAPPING_TUTOR, EcruteakCity_EventScript_TrappingTutorFriend
	msgbox EcruteakCity_Text_TrappingTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_ECRUTEAK_CITY_TRAPPING_TUTOR
	closemessage
	release
	end

EcruteakCity_EventScript_TrappingTutorSandTomb::
	msgbox EcruteakCity_Text_TrappingTutorSandTombWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_SAND_TOMB
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, EcruteakCity_EventScript_TrappingTutorDeclined
	applymovement LOCALID_ECRUTEAK_TRAPPING_TUTOR, Common_Movement_FaceRight
	msgbox EcruteakCity_Text_TrappingTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ECRUTEAK_TRAPPING_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 34, EcruteakCity_EventScript_TrappingTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 33, EcruteakCity_EventScript_TrappingTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_ECRUTEAK_CITY_TRAPPING_TUTOR, EcruteakCity_EventScript_TrappingTutorFriend
	msgbox EcruteakCity_Text_TrappingTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_ECRUTEAK_CITY_TRAPPING_TUTOR
	closemessage
	release
	end

EcruteakCity_EventScript_TrappingTutorSnapTrap::
	msgbox EcruteakCity_Text_TrappingTutorSnapTrapWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_SNAP_TRAP
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, EcruteakCity_EventScript_TrappingTutorDeclined
	applymovement LOCALID_ECRUTEAK_TRAPPING_TUTOR, Common_Movement_FaceRight
	msgbox EcruteakCity_Text_TrappingTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ECRUTEAK_TRAPPING_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 34, EcruteakCity_EventScript_TrappingTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 33, EcruteakCity_EventScript_TrappingTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_ECRUTEAK_CITY_TRAPPING_TUTOR, EcruteakCity_EventScript_TrappingTutorFriend
	msgbox EcruteakCity_Text_TrappingTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_ECRUTEAK_CITY_TRAPPING_TUTOR
	closemessage
	release
	end

EcruteakCity_EventScript_TrappingTutorWrap::
	msgbox EcruteakCity_Text_TrappingTutorWrapWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_WRAP
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, EcruteakCity_EventScript_TrappingTutorDeclined
	applymovement LOCALID_ECRUTEAK_TRAPPING_TUTOR, Common_Movement_FaceRight
	msgbox EcruteakCity_Text_TrappingTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ECRUTEAK_TRAPPING_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 34, EcruteakCity_EventScript_TrappingTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 33, EcruteakCity_EventScript_TrappingTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_ECRUTEAK_CITY_TRAPPING_TUTOR, EcruteakCity_EventScript_TrappingTutorFriend
	msgbox EcruteakCity_Text_TrappingTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_ECRUTEAK_CITY_TRAPPING_TUTOR
	closemessage
	release
	end

EcruteakCity_EventScript_TrappingTutorInfestation::
	msgbox EcruteakCity_Text_TrappingTutorInfestationWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_INFESTATION
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, EcruteakCity_EventScript_TrappingTutorDeclined
	applymovement LOCALID_ECRUTEAK_TRAPPING_TUTOR, Common_Movement_FaceRight
	msgbox EcruteakCity_Text_TrappingTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_ECRUTEAK_TRAPPING_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 34, EcruteakCity_EventScript_TrappingTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 33, EcruteakCity_EventScript_TrappingTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_ECRUTEAK_CITY_TRAPPING_TUTOR, EcruteakCity_EventScript_TrappingTutorFriend
	msgbox EcruteakCity_Text_TrappingTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_ECRUTEAK_CITY_TRAPPING_TUTOR
	closemessage
	release
	end

EcruteakCity_EventScript_TrappingTutorFriend::
	msgbox EcruteakCity_Text_TrappingTutorFriend, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_EventScript_TrappingTutorTeachPlayerBelow::
	applymovement LOCALID_ECRUTEAK_DRAGONAIR, EcruteakCity_Movement_TeachPlayerBelow1
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	playmoncry SPECIES_DRAGONAIR, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_ECRUTEAK_DRAGONAIR, EcruteakCity_Movement_TeachPlayerBelow2
	playse SE_LEDGE
	delay 16
	playse SE_LEDGE
	delay 16
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	return

EcruteakCity_Movement_TeachPlayerBelow1::
	walk_down
	face_left
	step_end

EcruteakCity_Movement_TeachPlayerBelow2::
	jump_in_place_left
	jump_in_place_left
	walk_up
	face_down
	step_end

EcruteakCity_EventScript_TrappingTutorTeachPlayerLeft::
	applymovement LOCALID_ECRUTEAK_DRAGONAIR, EcruteakCity_Movement_TeachPlayerLeft1
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	playmoncry SPECIES_DRAGONAIR, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_ECRUTEAK_DRAGONAIR, EcruteakCity_Movement_TeachPlayerLeft2
	playse SE_LEDGE
	delay 16
	playse SE_LEDGE
	delay 16
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	return

EcruteakCity_Movement_TeachPlayerLeft1::
	walk_down
	walk_left
	walk_left
	face_up
	step_end

EcruteakCity_Movement_TeachPlayerLeft2::
	jump_in_place_up
	jump_in_place_up
	walk_right
	walk_right
	walk_up
	face_down
	step_end

EcruteakCity_EventScript_TrappingTutorDeclined::
	msgbox EcruteakCity_Text_TrappingTutorDeclined, MSGBOX_DEFAULT
	closemessage
	release
	end

EcruteakCity_Text_TrappingTutorDeclined::
	.string "Aww, whatever. I bet you wouldn't even\n"
	.string "know how to set a trap anyway...$"

EcruteakCity_Text_TrappingTutorLetMeTeach:
	.string "Nothing beats a well-laid trap!\p"
	.string "By the time your opponent realises\n"
	.string "they want out, it's too late!\l"
	.string "They're already ensnared!\p"
	.string "So how about it? Want to learn how to\n"
	.string "set up some traps?$"

EcruteakCity_Text_TrappingTutorWhichMove:
	.string "Heck yeah! Go ahead and pick your\n"
	.string "poison. What are we working with here?$"

EcruteakCity_Text_TrappingTutorFireSpinWhichMon:
	.string "Fire Spin, wicked! That's real crafty.\n"
	.string "Who wants to learn it?$"

EcruteakCity_Text_TrappingTutorWhirlpoolWhichMon:
	.string "Whirlpool, wicked! That's real crafty.\n"
	.string "Who wants to learn it?$"

EcruteakCity_Text_TrappingTutorSandTombWhichMon:
	.string "Sand Tomb, wicked! That's real crafty.\n"
	.string "Who wants to learn it?$"

EcruteakCity_Text_TrappingTutorSnapTrapWhichMon:
	.string "Snap Trap, wicked! That's real crafty.\n"
	.string "Who wants to learn it?$"

EcruteakCity_Text_TrappingTutorWrapWhichMon:
	.string "Wrap, wicked! That's real crafty.\n"
	.string "Who wants to learn it?$"

EcruteakCity_Text_TrappingTutorInfestationWhichMon:
	.string "Infestation, wicked! That's real crafty.\n"
	.string "Who wants to learn it?$"

EcruteakCity_Text_TrappingTutorTeachingMove:
	.string "OK! Dragonair, you're up! It's trap time!$"

EcruteakCity_Text_TrappingTutorMoveTaught:
	.string "There! The trap is set.\p"
	.string "Man, I wish I could see the look on their\n"
	.string "face when it triggers, hahaha!$"

EcruteakCity_Text_TrappingTutorFriend:
	.string "Another trap to add to the collection.\p"
	.string "It's always good to work with a fellow\n"
	.string "craftsman, don't you agree?$"

@special ChooseMonForMoveTutor

@CRIT TUTOR 
@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@

MahoganyTown_EventScript_Murkrow::
	lock
	faceplayer
	playmoncry SPECIES_MURKROW, CRY_MODE_NORMAL
	msgbox MahoganyTown_Text_Murkrow, MSGBOX_DEFAULT
	waitmoncry
	applymovement LOCALID_MAHOGANY_MURKROW, Common_Movement_FaceDown
	waitmovement 0
	closemessage
	release
	end

MahoganyTown_Text_Murkrow:
	.string "Murkrow: Murkrow!$"

MahoganyTown_EventScript_HighCritTutor::
	lock
	faceplayer
	msgbox MahoganyTown_Text_HighCritTutorLetMeTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MahoganyTown_EventScript_HighCritTutorDeclined
	msgbox MahoganyTown_Text_HighCritTutorWhichMove, MSGBOX_DEFAULT
	waitmessage
	setvar VAR_0x8004, SCROLL_MULTI_HIGH_CRIT_TUTOR
	special ShowScrollableMultichoice
	waitstate
	switch VAR_RESULT
	case 0, MahoganyTown_EventScript_HighCritTutorAquaCutter
	case 1, MahoganyTown_EventScript_HighCritTutorAirCutter
	case 2, MahoganyTown_EventScript_HighCritTutorBlazeKick
	case 3, MahoganyTown_EventScript_HighCritTutorCrossPoison
	case 4, MahoganyTown_EventScript_HighCritTutorDragonClaw
	case 5, MahoganyTown_EventScript_HighCritTutorDrillPeck
	case 6, MahoganyTown_EventScript_HighCritTutorDrillRun
	case 7, MahoganyTown_EventScript_HighCritTutorLeafBlade
	case 8, MahoganyTown_EventScript_HighCritTutorNightSlash
	case 9, MahoganyTown_EventScript_HighCritTutorPsychoCut
	case 10, MahoganyTown_EventScript_HighCritTutorShadowClaw
	case 11, MahoganyTown_EventScript_HighCritTutorSlash
	case 12, MahoganyTown_EventScript_HighCritTutorSnipeShot
	case 13, MahoganyTown_EventScript_HighCritTutorXScissor
	case 14, MahoganyTown_EventScript_HighCritTutorDeclined
	case MULTI_B_PRESSED, MahoganyTown_EventScript_HighCritTutorDeclined
	end

MahoganyTown_EventScript_HighCritTutorAquaCutter::
	msgbox MahoganyTown_Text_HighCritTutorAquaCutterWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_AQUA_CUTTER
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MahoganyTown_EventScript_HighCritTutorDeclined
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FaceRight
	msgbox MahoganyTown_Text_HighCritTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 49, MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 48, MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR, MahoganyTown_EventScript_HighCritTutorFriend
	msgbox MahoganyTown_Text_HighCritTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorAirCutter::
	msgbox MahoganyTown_Text_HighCritTutorAirCutterWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_AIR_CUTTER
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MahoganyTown_EventScript_HighCritTutorDeclined
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FaceRight
	msgbox MahoganyTown_Text_HighCritTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 49, MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 48, MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR, MahoganyTown_EventScript_HighCritTutorFriend
	msgbox MahoganyTown_Text_HighCritTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorCrossPoison::
	msgbox MahoganyTown_Text_HighCritTutorCrossPoisonWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_CROSS_POISON
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MahoganyTown_EventScript_HighCritTutorDeclined
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FaceRight
	msgbox MahoganyTown_Text_HighCritTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 49, MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 48, MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR, MahoganyTown_EventScript_HighCritTutorFriend
	msgbox MahoganyTown_Text_HighCritTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorDrillRun::
	msgbox MahoganyTown_Text_HighCritTutorDrillRunWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_DRILL_RUN
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MahoganyTown_EventScript_HighCritTutorDeclined
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FaceRight
	msgbox MahoganyTown_Text_HighCritTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 49, MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 48, MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR, MahoganyTown_EventScript_HighCritTutorFriend
	msgbox MahoganyTown_Text_HighCritTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorLeafBlade::
	msgbox MahoganyTown_Text_HighCritTutorLeafBladeWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_LEAF_BLADE
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MahoganyTown_EventScript_HighCritTutorDeclined
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FaceRight
	msgbox MahoganyTown_Text_HighCritTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 49, MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 48, MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR, MahoganyTown_EventScript_HighCritTutorFriend
	msgbox MahoganyTown_Text_HighCritTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorNightSlash::
	msgbox MahoganyTown_Text_HighCritTutorNightSlashWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_NIGHT_SLASH
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MahoganyTown_EventScript_HighCritTutorDeclined
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FaceRight
	msgbox MahoganyTown_Text_HighCritTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 49, MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 48, MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR, MahoganyTown_EventScript_HighCritTutorFriend
	msgbox MahoganyTown_Text_HighCritTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorPsychoCut::
	msgbox MahoganyTown_Text_HighCritTutorPsychoCutWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_PSYCHO_CUT
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MahoganyTown_EventScript_HighCritTutorDeclined
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FaceRight
	msgbox MahoganyTown_Text_HighCritTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 49, MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 48, MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR, MahoganyTown_EventScript_HighCritTutorFriend
	msgbox MahoganyTown_Text_HighCritTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorShadowClaw::
	msgbox MahoganyTown_Text_HighCritTutorShadowClawWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_SHADOW_CLAW
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MahoganyTown_EventScript_HighCritTutorDeclined
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FaceRight
	msgbox MahoganyTown_Text_HighCritTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 49, MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 48, MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR, MahoganyTown_EventScript_HighCritTutorFriend
	msgbox MahoganyTown_Text_HighCritTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorSlash::
	msgbox MahoganyTown_Text_HighCritTutorSlashWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_SLASH
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MahoganyTown_EventScript_HighCritTutorDeclined
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FaceRight
	msgbox MahoganyTown_Text_HighCritTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 49, MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 48, MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR, MahoganyTown_EventScript_HighCritTutorFriend
	msgbox MahoganyTown_Text_HighCritTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorBlazeKick::
	msgbox MahoganyTown_Text_HighCritTutorBlazeKickWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_BLAZE_KICK
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MahoganyTown_EventScript_HighCritTutorDeclined
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FaceRight
	msgbox MahoganyTown_Text_HighCritTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 49, MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 48, MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR, MahoganyTown_EventScript_HighCritTutorFriend
	msgbox MahoganyTown_Text_HighCritTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorDragonClaw::
	msgbox MahoganyTown_Text_HighCritTutorDragonClawWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_DRAGON_CLAW
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MahoganyTown_EventScript_HighCritTutorDeclined
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FaceRight
	msgbox MahoganyTown_Text_HighCritTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 49, MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 48, MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR, MahoganyTown_EventScript_HighCritTutorFriend
	msgbox MahoganyTown_Text_HighCritTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorDrillPeck::
	msgbox MahoganyTown_Text_HighCritTutorDrillPeckWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_DRILL_PECK
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MahoganyTown_EventScript_HighCritTutorDeclined
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FaceRight
	msgbox MahoganyTown_Text_HighCritTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 49, MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 48, MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR, MahoganyTown_EventScript_HighCritTutorFriend
	msgbox MahoganyTown_Text_HighCritTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorSnipeShot::
	msgbox MahoganyTown_Text_HighCritTutorSnipeShotWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_SNIPE_SHOT
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MahoganyTown_EventScript_HighCritTutorDeclined
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FaceRight
	msgbox MahoganyTown_Text_HighCritTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 49, MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 48, MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR, MahoganyTown_EventScript_HighCritTutorFriend
	msgbox MahoganyTown_Text_HighCritTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorXScissor::
	msgbox MahoganyTown_Text_HighCritTutorXScissorWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, MOVE_X_SCISSOR
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, MahoganyTown_EventScript_HighCritTutorDeclined
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FaceRight
	msgbox MahoganyTown_Text_HighCritTutorTeachingMove, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAHOGANY_HIGH_CRIT_TUTOR, Common_Movement_FacePlayer
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_eq VAR_TEMP_1, 49, MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow
	call_if_eq VAR_TEMP_1, 48, MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft
	goto_if_set FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR, MahoganyTown_EventScript_HighCritTutorFriend
	msgbox MahoganyTown_Text_HighCritTutorMoveTaught, MSGBOX_DEFAULT
	setflag FLAG_TALKED_MAHOGANY_TOWN_HIGH_CRIT_TUTOR
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorFriend::
	msgbox MahoganyTown_Text_HighCritTutorFriend, MSGBOX_DEFAULT
	closemessage
	release
	end

MahoganyTown_EventScript_HighCritTutorTeachPlayerBelow::
	applymovement LOCALID_MAHOGANY_MURKROW, MahoganyTown_Movement_TeachPlayerBelow1
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	playmoncry SPECIES_MURKROW, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_MAHOGANY_MURKROW, MahoganyTown_Movement_TeachPlayerBelow2
	playse SE_LEDGE
	delay 16
	playse SE_LEDGE
	delay 16
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	return

MahoganyTown_Movement_TeachPlayerBelow1::
	walk_down
	face_left
	step_end

MahoganyTown_Movement_TeachPlayerBelow2::
	jump_in_place_left
	jump_in_place_left
	walk_up
	face_down
	step_end

MahoganyTown_EventScript_HighCritTutorTeachPlayerLeft::
	applymovement LOCALID_MAHOGANY_MURKROW, MahoganyTown_Movement_TeachPlayerLeft1
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	playmoncry SPECIES_MURKROW, CRY_MODE_NORMAL
	waitmoncry
	applymovement LOCALID_MAHOGANY_MURKROW, MahoganyTown_Movement_TeachPlayerLeft2
	playse SE_LEDGE
	delay 16
	playse SE_LEDGE
	delay 16
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	return

MahoganyTown_Movement_TeachPlayerLeft1::
	walk_down
	walk_left
	walk_left
	face_up
	step_end

MahoganyTown_Movement_TeachPlayerLeft2::
	jump_in_place_up
	jump_in_place_up
	walk_right
	walk_right
	walk_up
	face_down
	step_end

MahoganyTown_EventScript_HighCritTutorDeclined::
	msgbox MahoganyTown_Text_HighCritTutorDeclined, MSGBOX_DEFAULT
	closemessage
	release
	end

MahoganyTown_Text_HighCritTutorDeclined::
	.string "It's a dud... Womp-womp...$"

MahoganyTown_Text_HighCritTutorLetMeTeach:
	.string "Ding ding ding!\n"
	.string "And the slots are rolling!\p"
	.string "Behind door number one...\p"
	.string "7!\p"
	.string "Behind door number two...\p"
	.string "7!\p"
	.string "Behind door number three...?$"

MahoganyTown_Text_HighCritTutorWhichMove:
	.string "777! It's a critical hit!\n"
	.string "Congratulations! You've won...?$"

MahoganyTown_Text_HighCritTutorAquaCutterWhichMon:
	.string "Aqua Cutter! Applying the bonus\n"
	.string "multiplier to...?$"

MahoganyTown_Text_HighCritTutorAirCutterWhichMon:
	.string "Air Cutter! Applying the bonus\n"
	.string "multiplier to...?$"

MahoganyTown_Text_HighCritTutorCrossPoisonWhichMon:
	.string "Cross Poison! Applying the bonus\n"
	.string "multiplier to...?$"

MahoganyTown_Text_HighCritTutorDrillRunWhichMon:
	.string "Drill Run! Applying the bonus\n"
	.string "multiplier to...?$"

MahoganyTown_Text_HighCritTutorLeafBladeWhichMon:
	.string "Leaf Blade! Applying the bonus\n"
	.string "multiplier to...?$"

MahoganyTown_Text_HighCritTutorNightSlashWhichMon:
	.string "Night Slash! Applying the bonus\n"
	.string "multiplier to...?$"

MahoganyTown_Text_HighCritTutorPsychoCutWhichMon:
	.string "Psycho Cut! Applying the bonus\n"
	.string "multiplier to...?$"

MahoganyTown_Text_HighCritTutorShadowClawWhichMon:
	.string "Shadow Claw! Applying the bonus\n"
	.string "multiplier to...?$"

MahoganyTown_Text_HighCritTutorSlashWhichMon:
	.string "Slash! Applying the bonus\n"
	.string "multiplier to...?$"

MahoganyTown_Text_HighCritTutorBlazeKickWhichMon:
	.string "Blaze Kick! Applying the bonus\n"
	.string "multiplier to...?$"

MahoganyTown_Text_HighCritTutorDragonClawWhichMon:
	.string "Dragon Claw! Applying the bonus\n"
	.string "multiplier to...?$"

MahoganyTown_Text_HighCritTutorDrillPeckWhichMon:
	.string "Drill Peck! Applying the bonus\n"
	.string "multiplier to...?$"

MahoganyTown_Text_HighCritTutorSnipeShotWhichMon:
	.string "Snipe Shot! Applying the bonus\n"
	.string "multiplier to...?$"

MahoganyTown_Text_HighCritTutorXScissorWhichMon:
	.string "X-Scissor! Applying the bonus\n"
	.string "multiplier to...?$"

MahoganyTown_Text_HighCritTutorTeachingMove:
	.string "New high score! Murkrow, pay out the\n"
	.string "winnings, go go go!$"

MahoganyTown_Text_HighCritTutorMoveTaught:
	.string "Want to play again? (INSERT 1 COIN)$"

MahoganyTown_Text_HighCritTutorFriend:
	.string "Want to play again? (FREE!)$"
