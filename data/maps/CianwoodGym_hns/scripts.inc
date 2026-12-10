.set LOCALID_CIANWOOD_CHUCK, 1
.set LOCALID_CIANWOOD_CHUCK_ROCK_LEFT, 7
.set LOCALID_CIANWOOD_CHUCK_ROCK_RIGHT, 6
.set LOCALID_CIANWOOD_MIKEY, 9
.set LOCALID_CIANWOOD_RAPHAEL, 3

CianwoodGym_hns_MapScripts::
	.byte 0


CianwoodGym_EventScript_Statue::
	lock
	goto_if_set FLAG_DEFEATED_CIANWOOD_GYM, CianwoodGym_EventScript_Statue2
	msgbox CianwoodGym_Text_GymStatue, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodGym_EventScript_Statue2::
	msgbox CianwoodGym_Text_GymStatueCertified, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodGym_Text_GymStatue:
	.string "Cianwood City Pokémon Gym$"

CianwoodGym_Text_GymStatueCertified:
	.string "Cianwood City Pokémon Gym\p"
	.string "Chuck's Certified Trainers:\n"
	.string "{PLAYER}$"

CianwoodGym_EventScript_Chuck::
	lock
	faceplayer
	@goto_if_unset FLAG_HIDE_DOJO_CHUCK, CianwoodGym_EventScript_ChuckAtDojo
	@goto_if_set FLAG_VISITED_VERMILION_CITY, CianwoodGym_EventScript_ChuckGotoDojo
	goto_if_set FLAG_DEFEATED_CIANWOOD_GYM, CianwoodGym_EventScript_Chuck_Defeated
	msgbox CianwoodGym_Text_ChuckIntro1, MSGBOX_DEFAULT
	applymovement LOCALID_CIANWOOD_CHUCK, CianwoodGym_Movement_ChuckLeft
	waitmovement 0
	message CianwoodGym_Text_ChuckIntro2
	playse SE_M_ROCK_THROW
	applymovement LOCALID_CIANWOOD_CHUCK_ROCK_LEFT, Movement_SmashRock
	waitmovement 0

	delay 20

	applymovement LOCALID_CIANWOOD_CHUCK, CianwoodGym_Movement_ChuckRight
	waitmovement 0
	playse SE_M_ROCK_THROW
	applymovement LOCALID_CIANWOOD_CHUCK_ROCK_RIGHT, Movement_SmashRock
	waitmovement 0
	waitmessage
	turnobject LOCALID_CIANWOOD_CHUCK, DIR_SOUTH
	msgbox CianwoodGym_Text_ChuckIntro3, MSGBOX_DEFAULT
	@goto_if_set FLAG_DEFEATED_OLIVINE_CITY_GYM, CianwoodGym_EventScript_OlivineCheckMahog
	@goto_if_set FLAG_DEFEATED_MAHOGANY_TOWN_GYM, CianwoodGym_EventScript_MahogCheckOlivine
	special HealPlayerPartyStatusOnly
	goto CianwoodGym_EventScript_Chuck_Battle1

CianwoodGym_EventScript_ChuckVictory::
	message CianwoodGym_Text_GetStormBadge
	waitmessage
	call Common_EventScript_PlayGymBadgeFanfare
	msgbox CianwoodGym_Text_ChuckBadgeSpeech, MSGBOX_DEFAULT
	setflag FLAG_BADGE05_GET
	setflag FLAG_DEFEATED_CIANWOOD_GYM
	setflag FLAG_HIDE_ROUTE42_TEAPARTY
	setflag FLAG_TM_CLERK_COLLECTION_POST_CHUCK
	clearflag FLAG_HIDE_BLACKBELT_AND_KINGAMBIT
	addvar VAR_NUM_BADGES, 1
	setvar VAR_0x8008, 5
	call Common_EventScript_SetGymTrainers
	giveitem ITEM_TM_DRAIN_PUNCH
	msgbox CianwoodGym_Text_ChuckTMSpeech, MSGBOX_DEFAULT
	setvar VAR_GETFLY, 1
	setrespawn HEAL_LOCATION_CIANWOOD_CITY
	closemessage
	release
	end

CianwoodGym_EventScript_ChuckGotoDojo::
	msgbox CianwoodGym_Text_ChuckGotoDojo, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_DOJO_CHUCK
	release
	end

CianwoodGym_Text_ChuckGotoDojo:
	.string "WAHAHAHA {PLAYER}!\n"
	.string "I'm in the middle of my training!\p"
	.string "If you want another match, come to\n"
	.string "the FIGHTING DOJO in SAFFRON!$"	

CianwoodGym_EventScript_ChuckAtDojo::
	msgbox CianwoodGym_Text_ChuckAtDojo, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodGym_Text_ChuckAtDojo:
	.string "I will see you at the DOJO!\n"
	.string "WAHAHAHAHAHA$"

CianwoodGym_EventScript_OlivineCheckMahog::
	goto_if_set FLAG_DEFEATED_MAHOGANY_TOWN_GYM, CianwoodGym_EventScript_Chuck_Battle3
	goto CianwoodGym_EventScript_Chuck_Battle2

CianwoodGym_EventScript_MahogCheckOlivine::
	goto_if_set FLAG_DEFEATED_OLIVINE_CITY_GYM, CianwoodGym_EventScript_Chuck_Battle3
	goto CianwoodGym_EventScript_Chuck_Battle2
	
CianwoodGym_EventScript_Chuck_Battle1::
	trainerbattle_no_intro TRAINER_CHUCK_1, CianwoodGym_Text_ChuckIntro2
	goto CianwoodGym_EventScript_ChuckVictory

CianwoodGym_EventScript_Chuck_Battle2::
	trainerbattle_no_intro TRAINER_CAITLIN_CASTLE, CianwoodGym_Text_ChuckIntro2
	goto CianwoodGym_EventScript_ChuckVictory

CianwoodGym_EventScript_Chuck_Battle3::
	trainerbattle_no_intro TRAINER_THORTON_A, CianwoodGym_Text_ChuckIntro2
	goto CianwoodGym_EventScript_ChuckVictory

CianwoodGym_EventScript_Chuck_Defeated::
	msgbox CianwoodGym_Text_ChuckAfter, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodGym_Movement_ChuckLeft:
	jump_in_place_left
	step_end

CianwoodGym_Movement_ChuckRight:
	jump_in_place_right
	step_end

CianwoodGym_Text_ChuckIntro1:
	.string "Wahahah!\p"
	.string "So you've come this far!\p"
	.string "Let me tell you, I'm tough!\p"
	.string "My Pokémon will crush stones and\n"
	.string "shatter bones!\p"
	.string "Watch this!$"

CianwoodGym_Text_ChuckIntro2:
	.string "Chuck: Urggh!\n"
	.string "…\p"
	.string "Oooarrgh!$"

CianwoodGym_Text_ChuckIntro3:
	.string "There! Scared now, are you?\p"
	.string "What? It has nothing to do with\n"
	.string "Pokémon?\p"
	.string "...\p"
	.string "That's true!\p"
	.string "Come on. We shall do battle!$"

CianwoodGym_Text_ChuckLoss:
	.string "Wha? Huh? I lost?\p"
	.string "How about that!\n"
	.string "You're worthy of the Storm Badge!$"

CianwoodGym_Text_GetStormBadge:
	.string "{PLAYER} received Storm Badge.$"

CianwoodGym_Text_ChuckBadgeSpeech:
	.string "Here, take this too!$"

CianwoodGym_Text_ChuckTMSpeech:
	.string "That is Drain Punch.\p"
	.string "It lets you heal your HP while staying\n"
	.string "on the offensive.$"

CianwoodGym_Text_ChuckAfter:
	.string "Wahahah! I enjoyed battling you!\p"
	.string "But a loss is a loss!\p"
	.string "From now on, I'm going to train\n"
	.string "24 hours a day!$"

CianwoodGym_Text_ChuckRematch:
	.string "WAHAHAH! JOHTO CHAMPION!\p"
	.string "You've come back for more!\p"
	.string "I see your skills have improved!\p"
	.string "Ready to see who's stronger?$"

CianwoodGym_Text_ChuckRematchDefeat:
	.string "Wha? Huh? I lost?\n"
	.string "Again?$"

CianwoodGym_EventScript_B2B::
	lock
	playbgm MUS_HG_ENCOUNTER_BOY_2, FALSE
	playse SE_PIN
	applymovement LOCALID_CIANWOOD_MIKEY, Common_Movement_ExclamationMark
	delay 60
	applymovement LOCALID_CIANWOOD_MIKEY, Common_Movement_WalkRight1
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0 
	msgbox CianwoodGym_Text_BlackbeltKenjiSeen, MSGBOX_DEFAULT
	special HealPlayerPartyStatusOnly
	trainerbattle_no_intro TRAINER_MIKEY, CianwoodGym_Text_BlackbeltKenjiBeaten
	playbgm MUS_HG_ENCOUNTER_BOY_2, FALSE
	playse SE_PIN
	applymovement LOCALID_CIANWOOD_RAPHAEL, Common_Movement_ExclamationMark
	delay 60
	applymovement LOCALID_CIANWOOD_RAPHAEL, Common_Movement_WalkLeft1
	waitmovement 0
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0 
	msgbox CianwoodGym_Text_BlackbeltYoshiSeen, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_RAPHAEL, CianwoodGym_Text_BlackbeltYoshiBeaten
	setvar VAR_WHITNEY_GYM_B2B_STATE, 6
	release
	end

CianwoodGym_EventScript_Mikey::
	lock
	faceplayer
	msgbox CianwoodGym_Text_BlackbeltKenjiAfter, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodGym_Text_BlackbeltKenjiSeen:
    .string "I've training hard here.\p"
    .string "Behold the fruits of my labor!$"

CianwoodGym_Text_BlackbeltKenjiBeaten:
    .string "Waaaargh!$"

CianwoodGym_Text_BlackbeltKenjiAfter:
    .string "This calls for extreme measures.\p"
    .string "I must take to the hills and train\n"
    .string "in solitude.$"

CianwoodGym_EventScript_Raphael::
	lock
	faceplayer
	msgbox CianwoodGym_Text_BlackbeltYoshiAfter, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodGym_Text_BlackbeltYoshiSeen:
	.string "My Pokémon and I are bound togeth-\n"
	.string "er by friendship.\p"
	.string "Our bond will never be broken!$"

CianwoodGym_Text_BlackbeltYoshiBeaten:
	.string "This isn't real!$"

CianwoodGym_Text_BlackbeltYoshiAfter:
	.string "You seem to have a strong bond\n"
	.string "with your Pokémon too!$"

CianwoodGym_EventScript_Leonardo::
	trainerbattle_single TRAINER_LEONARDO CianwoodGym_Text_BlackbeltLaoSeen, CianwoodGym_Text_BlackbeltLaoBeaten
	msgbox CianwoodGym_Text_BlackbeltLaoAfter, MSGBOX_AUTOCLOSE
	end

CianwoodGym_Text_BlackbeltLaoSeen:
	.string "We martial artists fear nothing!$"

CianwoodGym_Text_BlackbeltLaoBeaten:
	.string "That's shocking!$"

CianwoodGym_Text_BlackbeltLaoAfter:
	.string "Fighting Pokémon are afraid of\n"
	.string "psychics…$"


CianwoodGym_EventScript_Nob::
	trainerbattle_single TRAINER_NOB CianwoodGym_Text_BlackbeltNobSeen, CianwoodGym_Text_BlackbeltNobBeaten
	msgbox CianwoodGym_Text_BlackbeltNobAfter, MSGBOX_AUTOCLOSE
	end

CianwoodGym_Text_BlackbeltNobSeen:
	.string "Words are useless.\n"
	.string "Let your fists do the talking!$"

CianwoodGym_Text_BlackbeltNobBeaten:
	.string "…$"

CianwoodGym_Text_BlackbeltNobAfter:
	.string "I lost! I'm speechless!$"

CianwoodGym_EventScript_Donatello::
	trainerbattle_single TRAINER_DONATELLO CianwoodGym_Text_BlackbeltLungSeen, CianwoodGym_Text_BlackbeltLungBeaten
	msgbox CianwoodGym_Text_BlackbeltLungAfter, MSGBOX_AUTOCLOSE
	end

CianwoodGym_Text_BlackbeltLungSeen:
	.string "My raging fists will shatter your\n"
	.string "Pokémon!$"

CianwoodGym_Text_BlackbeltLungBeaten:
	.string "I got shattered!$"

CianwoodGym_Text_BlackbeltLungAfter:
	.string "My Pokémon lost…\n"
	.string "My… my pride is shattered…$"

CianwoodGym_EventScript_GymGuide::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_CIANWOOD_GYM, CianwoodGym_EventScript_GymGuideAfter
	msgbox CianwoodCity_Text_GymGuide, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodGym_EventScript_GymGuideAfter::
	msgbox CianwoodCity_Text_GymGuideWin, MSGBOX_DEFAULT
	closemessage
	release
	end

CianwoodCity_Text_GymGuide:
	.string "The Pokémon Gym trainers here are\n"
	.string "macho bullies.\p"
	.string "If I stick around, they might\n"
	.string "come after me.\p"
	.string "Here's some advice: the Gym Leader\n"
	.string "uses the Fighting-type.\p"
	.string "So you should confound him with\n"
	.string "psychic Pokémon.\p"
	.string "Wipe out his Pokémon before they\n"
	.string "can use their physical strength.$"

CianwoodCity_Text_GymGuideWin:
	.string "{PLAYER}! You won!\n"
	.string "I could tell by looking at you!$"
