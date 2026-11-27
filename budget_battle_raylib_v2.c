#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// ============================================================================
// GAME CONSTANTS & CONFIGURATION
// ============================================================================
#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 700
#define SHIFT_PAY 610
#define SAVINGS_TARGET 8000
#define DAILY_ALLOWANCE 250
#define DAILY_UPKEEP 120
#define MIN_SHIFT_ENERGY 30

// ============================================================================
// PLAYER & VISUAL STATE STRUCTURES
// ============================================================================
struct Player
{
    char name[50];
    int money;
    int energy;
    int happiness;
    int totalEarnings;
    int totalExpenses;
    int isHired;
    int trainingCompleted;
    int workedToday;
    int friendship;  // Jelo bond score
    int loanedToJelo;
    int mikaBond;    // Mika bond score
    int bossTrust;   // Sir Dante trust score
    int drawerShort; // Total money lost from cashier mistakes
    int repaidMika;  // 1 = Mika's covered errors were repaid (or none occurred)
};

// Global pointers/textures adapted from realraylibgame.c so helper functions
// can render the active background and player HUD cleanly.
struct Player *currentPlayer = NULL;
Texture2D currentBg = {0};
Color currentBgTint = {255, 255, 255, 255};
bool showBlackSUVLayer = false;
bool showPhoneFrameLayer = false;
Texture2D layerBlackSUV = {0};
Texture2D layerPhoneFrame = {0};
int currentDay = 0; // 0 = menu/not in day loop, 1..30 = active day

// ============================================================================
// IMAGE ASSET PLACEHOLDERS (REPLACE THESE PATHS WITH YOUR DOWNLOADED IMAGES!)
// Suggested folder structure:
//   assets/bg/   -> scene backgrounds (1200x700 recommended)
//   assets/ui/   -> optional UI icons/panels if you expand later
// ============================================================================
// A. Story Backgrounds (9)
#define IMG_BG_STREET_HOME     "assets/bg/bg_street_home.png" //
#define IMG_BG_CARINDERIA      "assets/bg/bg_carinderia.png" //
#define IMG_BG_CAMPUS_HALLWAY  "assets/bg/bg_campus_hallway.png" //
#define IMG_BG_BRANCH_FRONT    "assets/bg/bg_branch_front.png" //
#define IMG_BG_DANTE_OFFICE    "assets/bg/bg_dante_office.png" // 
#define IMG_BG_BEDROOM         "assets/bg/bg_bedroom.png" //
#define IMG_BG_GROCERY         "assets/bg/bg_grocery.png" //
#define IMG_BG_STREET_FOOD     "assets/bg/bg_street_food.png" //
#define IMG_BG_EVENT_VENUE     "assets/bg/bg_event_venue.png" //
#define IMG_BG_BRANCH           "assets/bg/bg_branch.png"

// B. Minigame Backgrounds (4)
#define IMG_BG_PREP_TABLE      "assets/bg/bg_prep_table.png" //
#define IMG_BG_REGISTER        "assets/bg/bg_register.png" //
#define IMG_BG_SCAM_PHONE      "assets/bg/bg_scam_phone.png" //
#define IMG_BG_QUIZ_DESK       "assets/bg/bg_quiz_desk.png" //

// C. Screen Backgrounds (3)
#define IMG_BG_TITLE           "assets/bg/bg_title.png" //
#define IMG_BG_GAMEOVER        "assets/bg/bg_gameover.png" //
#define IMG_BG_ENDING          "assets/bg/bg_ending.png" //

// G. Six Existing Backgrounds (Meeting room skipped as unused)
#define IMG_BG_CLASSROOM       "assets/bg/classroom.png" //
#define IMG_BG_COUNTER         "assets/bg/fastfood_counter.png" //
#define IMG_BG_STOCKROOM       "assets/bg/stockroom.png" // 
#define IMG_BG_SIDEWALK        "assets/bg/sidewalk.png" //z
#define IMG_BG_JELO_DOOR       "assets/bg/jelo_door.png" 


#define IMG_BG_CHOICE          "assets/bg/bg_choice.png" //

// D. Food Backgrounds (3)
#define IMG_BG_FOOD_ZOBEL   "assets/bg/bg_zobel.png" //
#define IMG_BG_FASTFOOD_MEAL   "assets/bg/bg_fastfood_meal.png" //
#define IMG_BG_FOOD_FC  "assets/bg/bg_fc.png" //
#define IMG_BG_FOOD_SKIP   "assets/bg/bg_food_skip.png" //


// F. Transportation Backgrounds
#define IMG_BG_TRANSPO_JEEP    "assets/bg/bg_jeep.png" //
#define IMG_BG_TRANSPO_BUS    "assets/bg/bg_bus.png" //
#define IMG_BG_TRANSPO_ANGKAS    "assets/bg/bg_angkas.png" //

// E. Transparent Overlay Layers (PNG)
#define IMG_LAYER_BLACK_SUV    "assets/layers/black_suv.png"
#define IMG_LAYER_PHONE_FRAME  "assets/layers/phone_frame.png"

// WEEKEND CHOICE BACKGROUNDS
#define IMG_BG_HANGOUT_JELO  "assets/bg/bg_hangout_jelo.png" //
#define IMG_BG_HANGOUT_MIKA  "assets/bg/bg_hangout_mika.png" //

// ============================================================================
// FUNCTION DECLARATIONS
// ============================================================================
void ChangeBackground(Texture2D *bg, const char *newImagePath);
void SetBackgroundTint(Color tint);
void SetSceneLayers(bool blackSUV, bool phoneFrame);
void DrawCurrentBackground(void);
void displayStatus(struct Player player);
void updateMoney(struct Player *player, int amount);
void updateEnergy(struct Player *player, int amount);
void updateHappiness(struct Player *player, int amount);
int spendMoney(struct Player *player, int amount);
void loseMoney(struct Player *player, int amount);
bool DrawMenuButton(int x, int y, int width, int height, const char *text);
void showDayTransition(int day);
void showDialogue(const char speaker[], const char dialogue[]);
int showChoicePrompt(const char prompt[], const char *options[], int optionCount);
void showNoticeScreen(const char title[], const char message[], Color accentColor);
void startGame(struct Player *player);
void breakfastChoice(struct Player *player);
void transportationChoice(struct Player *player);
void orderCheckingGame(struct Player *player);
void customerServiceGame(struct Player *player);
void cashierChallenge(struct Player *player);
void cashierChallengeMedium(struct Player *player);
void cashierChallengeHard(struct Player *player);
void scamDetectiveEasy(struct Player *player);
void scamDetectiveMedium(struct Player *player);
void scamDetectiveHard(struct Player *player);
void budgetShoppingEasy(struct Player *player);
void budgetShoppingMedium(struct Player *player);
void budgetShoppingHard(struct Player *player);
void financialQuizEasy(struct Player *player);
void financialQuizMedium(struct Player *player);
void financialQuizHard(struct Player *player);
void multipleOrderGame(struct Player *player);
void weekendChoice(struct Player *player);
void weeklyReport(struct Player *player, int daysCompleted);
int completeWorkShift(struct Player *player);
void weekendWorkChoice(struct Player *player);

// ============================================================================
// CHARACTER PORTRAIT PLACEHOLDERS (REPLACE WITH YOUR CHARACTER IMAGES!)
// Suggested folder structure:
//   assets/chars/
// ============================================================================
#define IMG_CHAR_PLAYER     "assets/chars/player.png"
#define IMG_CHAR_JELO       "assets/chars/jelo.png"
#define IMG_CHAR_MIKA       "assets/chars/mika.png"
#define IMG_CHAR_SIR_DANTE  "assets/chars/sir_dante.png"
#define IMG_CHAR_NANAY      "assets/chars/nanay.png"
#define IMG_CHAR_PROFESSOR  "assets/chars/professor.png"
#define IMG_CHAR_RENZ       "assets/chars/renz.png"
#define IMG_CHAR_VILLAREAL  "assets/chars/villareal.png"

typedef struct {
    Texture2D player;
    Texture2D jelo;
    Texture2D mika;
    Texture2D sirDante;
    Texture2D nanay;
    Texture2D professor;
    Texture2D renz;
    Texture2D villareal;
    Texture2D customer;
} CharacterSprites;

CharacterSprites charSprites = {0};

static Texture2D LoadSpriteSafe(const char *path)
{
    Texture2D tex = {0};
    if (path != NULL && FileExists(path))
    {
        tex = LoadTexture(path);
    }
    return tex;
}

void LoadCharacterSprites(void)
{
    charSprites.player    = LoadSpriteSafe(IMG_CHAR_PLAYER);
    charSprites.jelo      = LoadSpriteSafe(IMG_CHAR_JELO);
    charSprites.mika      = LoadSpriteSafe(IMG_CHAR_MIKA);
    charSprites.sirDante  = LoadSpriteSafe(IMG_CHAR_SIR_DANTE);
    charSprites.nanay     = LoadSpriteSafe(IMG_CHAR_NANAY);
    charSprites.professor = LoadSpriteSafe(IMG_CHAR_PROFESSOR);
    charSprites.renz      = LoadSpriteSafe(IMG_CHAR_RENZ);
    charSprites.villareal = LoadSpriteSafe(IMG_CHAR_VILLAREAL);


    layerBlackSUV   = LoadSpriteSafe(IMG_LAYER_BLACK_SUV);
    layerPhoneFrame = LoadSpriteSafe(IMG_LAYER_PHONE_FRAME);
}

void UnloadCharacterSprites(void)
{
    if (charSprites.player.id > 0)    UnloadTexture(charSprites.player);
    if (charSprites.jelo.id > 0)      UnloadTexture(charSprites.jelo);
    if (charSprites.mika.id > 0)      UnloadTexture(charSprites.mika);
    if (charSprites.sirDante.id > 0)  UnloadTexture(charSprites.sirDante);
    if (charSprites.nanay.id > 0)     UnloadTexture(charSprites.nanay);
    if (charSprites.professor.id > 0) UnloadTexture(charSprites.professor);
    if (charSprites.renz.id > 0)      UnloadTexture(charSprites.renz);
    if (charSprites.villareal.id > 0) UnloadTexture(charSprites.villareal);
    if (charSprites.customer.id > 0)  UnloadTexture(charSprites.customer);

    if (layerBlackSUV.id > 0)   UnloadTexture(layerBlackSUV);
    if (layerPhoneFrame.id > 0) UnloadTexture(layerPhoneFrame);
}


// ============================================================================
// AUDIO ASSET PLACEHOLDERS (REPLACE THESE PATHS WITH YOUR AUDIO FILES!)
// Suggested folder structure:
//   assets/bgm/ -> looping background music (.ogg / .mp3 / .wav)
//   assets/sfx/ -> short sound effects (.wav / .ogg / .mp3)
// Note: If a file is not in the folder yet, the game safely skips it!
// ============================================================================

// A. Music (14 tracks)
#define AUDIO_BGM_TITLE        "assets/bgm/bgm_title.mp3"
#define AUDIO_BGM_DAILY        "assets/bgm/bgm_daily.wav"
#define AUDIO_BGM_WORK         "assets/bgm/bgm_work.wav"
#define AUDIO_BGM_MINIGAME     "assets/bgm/bgm_minigame.ogg"
#define AUDIO_BGM_SCAM         "assets/bgm/bgm_scam.wav"
#define AUDIO_BGM_MIKA         "assets/bgm/bgm_mika.wav"
#define AUDIO_BGM_SAD          "assets/bgm/bgm_sad.wav"
#define AUDIO_BGM_REVEAL       "assets/bgm/bgm_reveal.wav"
#define AUDIO_BGM_END_TRIUMPH  "assets/bgm/bgm_end_triumph.mp3"
#define AUDIO_BGM_RUSH         "assets/bgm/bgm_rush.wav"
#define AUDIO_BGM_PLAYFUL      "assets/bgm/bgm_playful.wav"
#define AUDIO_BGM_END_HOPEFUL  "assets/bgm/bgm_end_hopeful.wav"
#define AUDIO_BGM_END_TIRED    "assets/bgm/bgm_end_tired.wav"
#define AUDIO_BGM_GAMEOVER     "assets/bgm/bgm_gameover.wav"

// B. Ambience (18 tracks)
#define AUDIO_AMB_BEDROOM_DAY    "assets/amb/amb_bedroom_day.wav"
#define AUDIO_AMB_BEDROOM_NIGHT  "assets/amb/amb_bedroom_night.wav"
#define AUDIO_AMB_BOARDINGHOUSE  "assets/amb/amb_boardinghouse.wav"
#define AUDIO_AMB_CAMPUS         "assets/amb/amb_campus.wav"
#define AUDIO_AMB_CANTEEN        "assets/amb/amb_canteen.flac"
#define AUDIO_AMB_CLASSROOM      "assets/amb/amb_classroom.wav"
#define AUDIO_AMB_DESK           "assets/amb/amb_desk.wav"
#define AUDIO_AMB_EVENT          "assets/amb/amb_event.wav"
#define AUDIO_AMB_MARKET         "assets/amb/amb_market.flac"
#define AUDIO_AMB_OFFICE         "assets/amb/amb_office.wav"
#define AUDIO_AMB_PHONE_NIGHT    "assets/amb/amb_phone_night.mp3"
#define AUDIO_AMB_RAIN           "assets/amb/amb_rain.wav"
#define AUDIO_AMB_RESTAURANT     "assets/amb/amb_restaurant.wav"
#define AUDIO_AMB_STOCKROOM      "assets/amb/amb_stockroom.wav"
#define AUDIO_AMB_STREET_FRONT   "assets/amb/amb_street_front.wav"
#define AUDIO_AMB_STREET_MORNING "assets/amb/amb_street_morning.wav"
#define AUDIO_AMB_STREETFOOD     "assets/amb/amb_streetfood.wav"
#define AUDIO_AMB_WIND_CITY      "assets/amb/amb_wind_city.wav"

// C. Sound Effects (28 sounds)
#define AUDIO_SFX_TEXT_BLIP     "assets/sfx/sfx_text_blip.wav"
#define AUDIO_SFX_CLICK         "assets/sfx/sfx_click.wav"
#define AUDIO_SFX_HOVER         "assets/sfx/sfx_hover.wav"
#define AUDIO_SFX_CORRECT       "assets/sfx/sfx_correct.wav"
#define AUDIO_SFX_WRONG         "assets/sfx/sfx_wrong.wav"
#define AUDIO_SFX_PERFECT       "assets/sfx/sfx_perfect.wav"
#define AUDIO_SFX_MONEY_GAIN    "assets/sfx/sfx_money_gain.wav"
#define AUDIO_SFX_MONEY_LOSS    "assets/sfx/sfx_money_loss.wav"
#define AUDIO_SFX_COIN          "assets/sfx/sfx_coin.wav"
#define AUDIO_SFX_DOOR_BELL     "assets/sfx/sfx_door_bell.wav"
#define AUDIO_SFX_REGISTER_OPEN "assets/sfx/sfx_register_open.wav"
#define AUDIO_SFX_RECEIPT       "assets/sfx/sfx_receipt.wav"
#define AUDIO_SFX_TRAY          "assets/sfx/sfx_tray.wav"
#define AUDIO_SFX_SHIFT_DONE    "assets/sfx/sfx_shift_done.wav"
#define AUDIO_SFX_PHONE_NOTIF   "assets/sfx/sfx_phone_notif.wav"
#define AUDIO_SFX_PHONE_VIBRATE "assets/sfx/sfx_phone_vibrate.wav"
#define AUDIO_SFX_PHONE_RING    "assets/sfx/sfx_phone_ring.wav"
#define AUDIO_SFX_SCAM_ALERT    "assets/sfx/sfx_scam_alert.wav"
#define AUDIO_SFX_LOW_ENERGY    "assets/sfx/sfx_low_energy.wav"
#define AUDIO_SFX_LOW_HAPPY     "assets/sfx/sfx_low_happy.wav"
#define AUDIO_SFX_DAY_COMPLETE  "assets/sfx/sfx_day_complete.wav"
#define AUDIO_SFX_SAVE          "assets/sfx/sfx_save.wav"
#define AUDIO_SFX_SUV           "assets/sfx/sfx_suv.wav"
#define AUDIO_SFX_KNOCK         "assets/sfx/sfx_knock.wav"
#define AUDIO_SFX_DOOR_OPEN     "assets/sfx/sfx_door_open.wav"
#define AUDIO_SFX_HEARTBEAT     "assets/sfx/sfx_heartbeat.wav"
#define AUDIO_SFX_STING_REVEAL  "assets/sfx/sfx_sting_reveal.wav"
#define AUDIO_SFX_GAMEOVER      "assets/sfx/sfx_gameover.wav"

typedef enum {
    AMB_NONE = 0,
    AMB_BEDROOM_DAY,
    AMB_BEDROOM_NIGHT,
    AMB_BOARDINGHOUSE,
    AMB_CAMPUS,
    AMB_CANTEEN,
    AMB_CLASSROOM,
    AMB_DESK,
    AMB_EVENT,
    AMB_MARKET,
    AMB_OFFICE,
    AMB_PHONE_NIGHT,
    AMB_RAIN,
    AMB_RESTAURANT,
    AMB_STOCKROOM,
    AMB_STREET_FRONT,
    AMB_STREET_MORNING,
    AMB_STREETFOOD,
    AMB_WIND_CITY,
    AMB_COUNT
} AmbId;

typedef enum {
    BGM_NONE = 0,
    BGM_TITLE,
    BGM_DAILY,
    BGM_WORK,
    BGM_MINIGAME,
    BGM_SCAM,
    BGM_MIKA,
    BGM_SAD,
    BGM_REVEAL,
    BGM_END_TRIUMPH,
    BGM_RUSH,
    BGM_PLAYFUL,
    BGM_END_HOPEFUL,
    BGM_END_TIRED,
    BGM_GAMEOVER,
    BGM_COUNT
} BgmId;

typedef struct {
    Music bgmTracks[BGM_COUNT];
    bool  bgmLoaded[BGM_COUNT];
    BgmId activeBgm;

    Music ambTracks[AMB_COUNT];
    bool  ambLoaded[AMB_COUNT];
    AmbId activeAmb;

    Sound sfxTextBlip;
    Sound sfxClick;
    Sound sfxHover;
    Sound sfxCorrect;
    Sound sfxWrong;
    Sound sfxPerfect;
    Sound sfxMoneyGain;
    Sound sfxMoneyLoss;
    Sound sfxCoin;
    Sound sfxDoorBell;
    Sound sfxRegisterOpen;
    Sound sfxReceipt;
    Sound sfxTray;
    Sound sfxShiftDone;
    Sound sfxPhoneNotif;
    Sound sfxPhoneVibrate;
    Sound sfxPhoneRing;
    Sound sfxScamAlert;
    Sound sfxLowEnergy;
    Sound sfxLowHappy;
    Sound sfxDayComplete;
    Sound sfxSave;
    Sound sfxSuv;
    Sound sfxKnock;
    Sound sfxDoorOpen;
    Sound sfxHeartbeat;
    Sound sfxStingReveal;
    Sound sfxGameover;
} GameAudio;

GameAudio gameAudio = {0};
static int lastHoveredButtonId = 0;
static int frameHoveredButtonId = 0;
static bool lowEnergyWarned = false;
static bool lowHappyWarned = false;

static Music LoadMusicSafe(const char *path, bool *loadedOut)
{
    Music m = {0};
    *loadedOut = false;
    if (path != NULL && FileExists(path))
    {
        m = LoadMusicStream(path);
        m.looping = true;
        *loadedOut = true;
    }
    return m;
}

static Sound LoadSoundSafe(const char *path)
{
    Sound s = {0};
    if (path != NULL && FileExists(path))
    {
        s = LoadSound(path);
    }
    return s;
}

static void PlaySfxSafe(Sound s)
{
    if (s.frameCount > 0)
    {
        PlaySound(s);
    }
}

void PlayAmb(AmbId id)
{
    if (id == gameAudio.activeAmb)
        return;

    if (gameAudio.activeAmb != AMB_NONE && gameAudio.ambLoaded[gameAudio.activeAmb])
    {
        StopMusicStream(gameAudio.ambTracks[gameAudio.activeAmb]);
    }

    gameAudio.activeAmb = id;

    if (id != AMB_NONE && gameAudio.ambLoaded[id])
    {
        PlayMusicStream(gameAudio.ambTracks[id]);
    }
}

void PlayBgm(BgmId id)
{
    if (id == gameAudio.activeBgm)
        return;

    if (gameAudio.activeBgm != BGM_NONE && gameAudio.bgmLoaded[gameAudio.activeBgm])
    {
        StopMusicStream(gameAudio.bgmTracks[gameAudio.activeBgm]);
    }

    gameAudio.activeBgm = id;

    if (id != BGM_NONE && gameAudio.bgmLoaded[id])
    {
        PlayMusicStream(gameAudio.bgmTracks[id]);
    }
}

void UpdateGameAudio(void)
{
    // Track hover transitions across frames so sfx_hover ticks once per button hover
    if (frameHoveredButtonId != 0 && frameHoveredButtonId != lastHoveredButtonId)
    {
        PlaySfxSafe(gameAudio.sfxHover);
    }
    lastHoveredButtonId = frameHoveredButtonId;
    frameHoveredButtonId = 0;

    if (gameAudio.activeBgm != BGM_NONE && gameAudio.bgmLoaded[gameAudio.activeBgm])
    {
        UpdateMusicStream(gameAudio.bgmTracks[gameAudio.activeBgm]);
    }

    if (gameAudio.activeAmb != AMB_NONE && gameAudio.ambLoaded[gameAudio.activeAmb])
    {
        UpdateMusicStream(gameAudio.ambTracks[gameAudio.activeAmb]);
    }
}

void LoadGameAudio(void)
{
    InitAudioDevice();
    SetMasterVolume(0.85f);

    gameAudio.bgmTracks[BGM_TITLE]       = LoadMusicSafe(AUDIO_BGM_TITLE,       &gameAudio.bgmLoaded[BGM_TITLE]);
    gameAudio.bgmTracks[BGM_DAILY]       = LoadMusicSafe(AUDIO_BGM_DAILY,       &gameAudio.bgmLoaded[BGM_DAILY]);
    gameAudio.bgmTracks[BGM_WORK]        = LoadMusicSafe(AUDIO_BGM_WORK,        &gameAudio.bgmLoaded[BGM_WORK]);
    gameAudio.bgmTracks[BGM_MINIGAME]    = LoadMusicSafe(AUDIO_BGM_MINIGAME,    &gameAudio.bgmLoaded[BGM_MINIGAME]);
    gameAudio.bgmTracks[BGM_SCAM]        = LoadMusicSafe(AUDIO_BGM_SCAM,        &gameAudio.bgmLoaded[BGM_SCAM]);
    gameAudio.bgmTracks[BGM_MIKA]        = LoadMusicSafe(AUDIO_BGM_MIKA,        &gameAudio.bgmLoaded[BGM_MIKA]);
    gameAudio.bgmTracks[BGM_SAD]         = LoadMusicSafe(AUDIO_BGM_SAD,         &gameAudio.bgmLoaded[BGM_SAD]);
    gameAudio.bgmTracks[BGM_REVEAL]      = LoadMusicSafe(AUDIO_BGM_REVEAL,      &gameAudio.bgmLoaded[BGM_REVEAL]);
    gameAudio.bgmTracks[BGM_END_TRIUMPH] = LoadMusicSafe(AUDIO_BGM_END_TRIUMPH, &gameAudio.bgmLoaded[BGM_END_TRIUMPH]);
    gameAudio.bgmTracks[BGM_RUSH]        = LoadMusicSafe(AUDIO_BGM_RUSH,        &gameAudio.bgmLoaded[BGM_RUSH]);
    gameAudio.bgmTracks[BGM_PLAYFUL]     = LoadMusicSafe(AUDIO_BGM_PLAYFUL,     &gameAudio.bgmLoaded[BGM_PLAYFUL]);
    gameAudio.bgmTracks[BGM_END_HOPEFUL] = LoadMusicSafe(AUDIO_BGM_END_HOPEFUL, &gameAudio.bgmLoaded[BGM_END_HOPEFUL]);
    gameAudio.bgmTracks[BGM_END_TIRED]   = LoadMusicSafe(AUDIO_BGM_END_TIRED,   &gameAudio.bgmLoaded[BGM_END_TIRED]);
    gameAudio.bgmTracks[BGM_GAMEOVER]    = LoadMusicSafe(AUDIO_BGM_GAMEOVER,    &gameAudio.bgmLoaded[BGM_GAMEOVER]);

    // Ending tracks & gameover track play as short pieces rather than infinite loops
    if (gameAudio.bgmLoaded[BGM_END_TRIUMPH]) gameAudio.bgmTracks[BGM_END_TRIUMPH].looping = false;
    if (gameAudio.bgmLoaded[BGM_END_HOPEFUL]) gameAudio.bgmTracks[BGM_END_HOPEFUL].looping = false;
    if (gameAudio.bgmLoaded[BGM_END_TIRED])   gameAudio.bgmTracks[BGM_END_TIRED].looping = false;
    if (gameAudio.bgmLoaded[BGM_GAMEOVER])    gameAudio.bgmTracks[BGM_GAMEOVER].looping = false;

    gameAudio.ambTracks[AMB_BEDROOM_DAY]    = LoadMusicSafe(AUDIO_AMB_BEDROOM_DAY,    &gameAudio.ambLoaded[AMB_BEDROOM_DAY]);
    gameAudio.ambTracks[AMB_BEDROOM_NIGHT]  = LoadMusicSafe(AUDIO_AMB_BEDROOM_NIGHT,  &gameAudio.ambLoaded[AMB_BEDROOM_NIGHT]);
    gameAudio.ambTracks[AMB_BOARDINGHOUSE]  = LoadMusicSafe(AUDIO_AMB_BOARDINGHOUSE,  &gameAudio.ambLoaded[AMB_BOARDINGHOUSE]);
    gameAudio.ambTracks[AMB_CAMPUS]         = LoadMusicSafe(AUDIO_AMB_CAMPUS,         &gameAudio.ambLoaded[AMB_CAMPUS]);
    gameAudio.ambTracks[AMB_CANTEEN]        = LoadMusicSafe(AUDIO_AMB_CANTEEN,        &gameAudio.ambLoaded[AMB_CANTEEN]);
    gameAudio.ambTracks[AMB_CLASSROOM]      = LoadMusicSafe(AUDIO_AMB_CLASSROOM,      &gameAudio.ambLoaded[AMB_CLASSROOM]);
    gameAudio.ambTracks[AMB_DESK]           = LoadMusicSafe(AUDIO_AMB_DESK,           &gameAudio.ambLoaded[AMB_DESK]);
    gameAudio.ambTracks[AMB_EVENT]          = LoadMusicSafe(AUDIO_AMB_EVENT,          &gameAudio.ambLoaded[AMB_EVENT]);
    gameAudio.ambTracks[AMB_MARKET]         = LoadMusicSafe(AUDIO_AMB_MARKET,         &gameAudio.ambLoaded[AMB_MARKET]);
    gameAudio.ambTracks[AMB_OFFICE]         = LoadMusicSafe(AUDIO_AMB_OFFICE,         &gameAudio.ambLoaded[AMB_OFFICE]);
    gameAudio.ambTracks[AMB_PHONE_NIGHT]    = LoadMusicSafe(AUDIO_AMB_PHONE_NIGHT,    &gameAudio.ambLoaded[AMB_PHONE_NIGHT]);
    gameAudio.ambTracks[AMB_RAIN]           = LoadMusicSafe(AUDIO_AMB_RAIN,           &gameAudio.ambLoaded[AMB_RAIN]);
    gameAudio.ambTracks[AMB_RESTAURANT]     = LoadMusicSafe(AUDIO_AMB_RESTAURANT,     &gameAudio.ambLoaded[AMB_RESTAURANT]);
    gameAudio.ambTracks[AMB_STOCKROOM]      = LoadMusicSafe(AUDIO_AMB_STOCKROOM,      &gameAudio.ambLoaded[AMB_STOCKROOM]);
    gameAudio.ambTracks[AMB_STREET_FRONT]   = LoadMusicSafe(AUDIO_AMB_STREET_FRONT,   &gameAudio.ambLoaded[AMB_STREET_FRONT]);
    gameAudio.ambTracks[AMB_STREET_MORNING] = LoadMusicSafe(AUDIO_AMB_STREET_MORNING, &gameAudio.ambLoaded[AMB_STREET_MORNING]);
    gameAudio.ambTracks[AMB_STREETFOOD]     = LoadMusicSafe(AUDIO_AMB_STREETFOOD,     &gameAudio.ambLoaded[AMB_STREETFOOD]);
    gameAudio.ambTracks[AMB_WIND_CITY]      = LoadMusicSafe(AUDIO_AMB_WIND_CITY,      &gameAudio.ambLoaded[AMB_WIND_CITY]);

    gameAudio.sfxTextBlip     = LoadSoundSafe(AUDIO_SFX_TEXT_BLIP);
    gameAudio.sfxClick        = LoadSoundSafe(AUDIO_SFX_CLICK);
    gameAudio.sfxHover        = LoadSoundSafe(AUDIO_SFX_HOVER);
    gameAudio.sfxCorrect      = LoadSoundSafe(AUDIO_SFX_CORRECT);
    gameAudio.sfxWrong        = LoadSoundSafe(AUDIO_SFX_WRONG);
    gameAudio.sfxPerfect      = LoadSoundSafe(AUDIO_SFX_PERFECT);
    gameAudio.sfxMoneyGain    = LoadSoundSafe(AUDIO_SFX_MONEY_GAIN);
    gameAudio.sfxMoneyLoss    = LoadSoundSafe(AUDIO_SFX_MONEY_LOSS);
    gameAudio.sfxCoin         = LoadSoundSafe(AUDIO_SFX_COIN);
    gameAudio.sfxDoorBell     = LoadSoundSafe(AUDIO_SFX_DOOR_BELL);
    gameAudio.sfxRegisterOpen = LoadSoundSafe(AUDIO_SFX_REGISTER_OPEN);
    gameAudio.sfxReceipt      = LoadSoundSafe(AUDIO_SFX_RECEIPT);
    gameAudio.sfxTray         = LoadSoundSafe(AUDIO_SFX_TRAY);
    gameAudio.sfxShiftDone    = LoadSoundSafe(AUDIO_SFX_SHIFT_DONE);
    gameAudio.sfxPhoneNotif   = LoadSoundSafe(AUDIO_SFX_PHONE_NOTIF);
    gameAudio.sfxPhoneVibrate = LoadSoundSafe(AUDIO_SFX_PHONE_VIBRATE);
    gameAudio.sfxPhoneRing    = LoadSoundSafe(AUDIO_SFX_PHONE_RING);
    gameAudio.sfxScamAlert    = LoadSoundSafe(AUDIO_SFX_SCAM_ALERT);
    gameAudio.sfxLowEnergy    = LoadSoundSafe(AUDIO_SFX_LOW_ENERGY);
    gameAudio.sfxLowHappy     = LoadSoundSafe(AUDIO_SFX_LOW_HAPPY);
    gameAudio.sfxDayComplete  = LoadSoundSafe(AUDIO_SFX_DAY_COMPLETE);
    gameAudio.sfxSave         = LoadSoundSafe(AUDIO_SFX_SAVE);
    gameAudio.sfxSuv          = LoadSoundSafe(AUDIO_SFX_SUV);
    gameAudio.sfxKnock        = LoadSoundSafe(AUDIO_SFX_KNOCK);
    gameAudio.sfxDoorOpen     = LoadSoundSafe(AUDIO_SFX_DOOR_OPEN);
    gameAudio.sfxHeartbeat    = LoadSoundSafe(AUDIO_SFX_HEARTBEAT);
    gameAudio.sfxStingReveal  = LoadSoundSafe(AUDIO_SFX_STING_REVEAL);
    gameAudio.sfxGameover     = LoadSoundSafe(AUDIO_SFX_GAMEOVER);
}

void UnloadGameAudio(void)
{
    for (int i = 1; i < BGM_COUNT; i++)
    {
        if (gameAudio.bgmLoaded[i])
        {
            UnloadMusicStream(gameAudio.bgmTracks[i]);
            gameAudio.bgmLoaded[i] = false;
        }
    }

    for (int i = 1; i < AMB_COUNT; i++)
    {
        if (gameAudio.ambLoaded[i])
        {
            UnloadMusicStream(gameAudio.ambTracks[i]);
            gameAudio.ambLoaded[i] = false;
        }
    }

    if (gameAudio.sfxTextBlip.frameCount > 0)     UnloadSound(gameAudio.sfxTextBlip);
    if (gameAudio.sfxClick.frameCount > 0)        UnloadSound(gameAudio.sfxClick);
    if (gameAudio.sfxHover.frameCount > 0)        UnloadSound(gameAudio.sfxHover);
    if (gameAudio.sfxCorrect.frameCount > 0)      UnloadSound(gameAudio.sfxCorrect);
    if (gameAudio.sfxWrong.frameCount > 0)        UnloadSound(gameAudio.sfxWrong);
    if (gameAudio.sfxPerfect.frameCount > 0)      UnloadSound(gameAudio.sfxPerfect);
    if (gameAudio.sfxMoneyGain.frameCount > 0)    UnloadSound(gameAudio.sfxMoneyGain);
    if (gameAudio.sfxMoneyLoss.frameCount > 0)    UnloadSound(gameAudio.sfxMoneyLoss);
    if (gameAudio.sfxCoin.frameCount > 0)         UnloadSound(gameAudio.sfxCoin);
    if (gameAudio.sfxDoorBell.frameCount > 0)     UnloadSound(gameAudio.sfxDoorBell);
    if (gameAudio.sfxRegisterOpen.frameCount > 0) UnloadSound(gameAudio.sfxRegisterOpen);
    if (gameAudio.sfxReceipt.frameCount > 0)      UnloadSound(gameAudio.sfxReceipt);
    if (gameAudio.sfxTray.frameCount > 0)         UnloadSound(gameAudio.sfxTray);
    if (gameAudio.sfxShiftDone.frameCount > 0)    UnloadSound(gameAudio.sfxShiftDone);
    if (gameAudio.sfxPhoneNotif.frameCount > 0)   UnloadSound(gameAudio.sfxPhoneNotif);
    if (gameAudio.sfxPhoneVibrate.frameCount > 0) UnloadSound(gameAudio.sfxPhoneVibrate);
    if (gameAudio.sfxPhoneRing.frameCount > 0)    UnloadSound(gameAudio.sfxPhoneRing);
    if (gameAudio.sfxScamAlert.frameCount > 0)    UnloadSound(gameAudio.sfxScamAlert);
    if (gameAudio.sfxLowEnergy.frameCount > 0)    UnloadSound(gameAudio.sfxLowEnergy);
    if (gameAudio.sfxLowHappy.frameCount > 0)     UnloadSound(gameAudio.sfxLowHappy);
    if (gameAudio.sfxDayComplete.frameCount > 0)  UnloadSound(gameAudio.sfxDayComplete);
    if (gameAudio.sfxSave.frameCount > 0)         UnloadSound(gameAudio.sfxSave);
    if (gameAudio.sfxSuv.frameCount > 0)          UnloadSound(gameAudio.sfxSuv);
    if (gameAudio.sfxKnock.frameCount > 0)        UnloadSound(gameAudio.sfxKnock);
    if (gameAudio.sfxDoorOpen.frameCount > 0)     UnloadSound(gameAudio.sfxDoorOpen);
    if (gameAudio.sfxHeartbeat.frameCount > 0)    UnloadSound(gameAudio.sfxHeartbeat);
    if (gameAudio.sfxStingReveal.frameCount > 0)  UnloadSound(gameAudio.sfxStingReveal);
    if (gameAudio.sfxGameover.frameCount > 0)     UnloadSound(gameAudio.sfxGameover);

    if (IsAudioDeviceReady())
    {
        CloseAudioDevice();
    }
}

// ----------------------------------------------------------------------------------------------------------------

// days
void day1Story(struct Player *player);
void day2Story(struct Player *player);
void day3Story(struct Player *player);
void day4Story(struct Player *player);
void day5Story(struct Player *player);
void day6Story(struct Player *player);
void day7Story(struct Player *player);
void day8Story(struct Player *player);
void day9Story(struct Player *player);
void day10Story(struct Player *player);
void day11Story(struct Player *player);
void day12Story(struct Player *player);
void day13Story(struct Player *player);
void day14Story(struct Player *player);
void day15Story(struct Player *player);
void day16Story(struct Player *player);
void day17Story(struct Player *player);
void day18Story(struct Player *player);
void day19Story(struct Player *player);
void day20Story(struct Player *player);
void day21Story(struct Player *player);
void day22Story(struct Player *player);
void day23Story(struct Player *player);
void day24Story(struct Player *player);
void day25Story(struct Player *player);
void day26Story(struct Player *player);
void day27Story(struct Player *player);
void day28Story(struct Player *player);
void day29Story(struct Player *player);
void day30Story(struct Player *player);
void showEnding(struct Player *player);

// ============================================================================
// MAIN ENTRY POINT & RAYLIB MENU LOOP
// ============================================================================
int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Budget Battle - 30 Days to Survive");
    SetTargetFPS(60);
    LoadCharacterSprites();
    LoadGameAudio();

    struct Player player = {0};
    int menuState = 0; // 0 = Main Menu, 1 = Name Input, 3 = Launch Game, 4 = Continue
    int letterCount = 0;

    // C. Screens: Main menu and character creation use bg_title
    ChangeBackground(&currentBg, IMG_BG_TITLE);
    PlayBgm(BGM_TITLE);

    while (!WindowShouldClose())
    {
        UpdateGameAudio();
        BeginDrawing();
        ClearBackground(BLACK);
        DrawCurrentBackground();
        if (currentPlayer != NULL)
            displayStatus(*currentPlayer);
        switch (menuState)
        {
        case 0: // [MAIN MENU]
        {
            int titleWidth1 = MeasureText("========================", 20);
            int titleWidth2 = MeasureText("Budget Battle", 48);
            int titleWidth3 = MeasureText("30 Days to Survive", 22);
            int menuWidth = MeasureText("MAIN MENU", 24);

            DrawText("========================", (SCREEN_WIDTH - titleWidth1) / 2, 95, 20, WHITE);
            DrawText("Budget Battle", (SCREEN_WIDTH - titleWidth2) / 2, 130, 48, MAROON);
            DrawText("30 Days to Survive", (SCREEN_WIDTH - titleWidth3) / 2, 188, 22, LIGHTGRAY);
            DrawText("========================", (SCREEN_WIDTH - titleWidth1) / 2, 222, 20, WHITE);
            DrawText("MAIN MENU", (SCREEN_WIDTH - menuWidth) / 2, 275, 24, GOLD);

            if (DrawMenuButton(475, 335, 250, 50, "1. Start Game"))
            {
                memset(player.name, 0, sizeof(player.name));
                letterCount = 0;
                menuState = 1;
            }
            if (DrawMenuButton(475, 405, 250, 50, "2. Continue Game"))
            {
                menuState = 4;
            }
            if (DrawMenuButton(475, 475, 250, 50, "3. Quit Game"))
            {
                if (currentBg.id > 0)
                    UnloadTexture(currentBg);
                UnloadCharacterSprites();
                UnloadGameAudio();
                CloseWindow();
                return 0;
            }
            break;
        }

        case 1: // [CHARACTER CREATION - NAME]
        {
            int titleWidth4 = MeasureText("================================", 20);
            int titleWidth5 = MeasureText("CHARACTER CREATION", 24);
            int titleWidth6 = MeasureText("Enter your character's name:", 22);

            DrawText("================================", (SCREEN_WIDTH - titleWidth4) / 2, 80, 20, WHITE);
            DrawText("CHARACTER CREATION", (SCREEN_WIDTH - titleWidth5) / 2, 110, 24, MAROON);
            DrawText("================================", (SCREEN_WIDTH - titleWidth4) / 2, 140, 20, WHITE);
            DrawText("Enter your character's name:", (SCREEN_WIDTH - titleWidth6) / 2, 200, 22, WHITE);

            int key = GetCharPressed();
            while (key > 0)
            {
                if ((key >= 32) && (key <= 125) && (letterCount < 49))
                {
                    player.name[letterCount] = (char)key;
                    player.name[letterCount + 1] = '\0';
                    letterCount++;
                }
                key = GetCharPressed();
            }

            if (IsKeyPressed(KEY_BACKSPACE) && letterCount > 0)
            {
                letterCount--;
                player.name[letterCount] = '\0';
            }

            DrawRectangle((SCREEN_WIDTH - 340) / 2, 242, 340, 50, LIGHTGRAY);
            DrawRectangleLines((SCREEN_WIDTH - 340) / 2, 242, 340, 50, WHITE);
            DrawText(player.name, (SCREEN_WIDTH - 340) / 2 + 15, 257, 20, BLACK);

            DrawText("Press ENTER to start your 30-day run", (SCREEN_WIDTH - 340) / 2, 315, 16, LIGHTGRAY);

            if (IsKeyPressed(KEY_ENTER) && letterCount > 0)
            {
                menuState = 3;
            }
            break;
        }

        case 3: // [EXIT MENU LOOP TO START 30-DAY STORY]
            menuState = 99;
            break;

        case 4: // [CONTINUE SCREEN PLACEHOLDER]
        {
            const char *msg = "No saved game yet. Start a new 30-day run!";
            int msgW = MeasureText(msg, 22);
            DrawText(msg, (SCREEN_WIDTH - msgW) / 2, 210, 22, GOLD);

            if (DrawMenuButton((SCREEN_WIDTH - 220) / 2, 290, 220, 48, "Back to Menu"))
            {
                menuState = 0;
            }
            break;
        }
        }

        EndDrawing();

        if (menuState == 99)
        {
            break;
        }
    }

    // Initialize full story stats from budget_battle.c before starting Day 1
    if (!WindowShouldClose() && player.name[0] != '\0')
    {
        player.money = 0;
        player.energy = 80;
        player.happiness = 80;
        player.totalEarnings = 0;
        player.totalExpenses = 0;
        player.isHired = 0;
        player.trainingCompleted = 0;
        player.workedToday = 0;
        player.friendship = 0;
        player.loanedToJelo = 0;
        player.mikaBond = 0;
        player.bossTrust = 0;
        player.drawerShort = 0;
        player.repaidMika = 0;

        startGame(&player);
    }

    if (currentBg.id > 0)
    {
        UnloadTexture(currentBg);
    }
    UnloadCharacterSprites();
    UnloadGameAudio();
    CloseWindow();
    return 0;
}

// ============================================================================
// VISUAL & UI HELPERS 
// ============================================================================

// Safely unloads any previous background texture and loads the new one.
// If the placeholder file isn't found yet, currentBg.id stays 0 and the dark/colored
// fallback still renders cleanly without crashing.
static char lastPartnerSpeaker[64] = "";

void ChangeBackground(Texture2D *bg, const char *newImagePath)
{
    currentBgTint = WHITE;
    showBlackSUVLayer = false;
    showPhoneFrameLayer = false;
    lastPartnerSpeaker[0] = '\0';

    if (bg->id > 0)
    {
        UnloadTexture(*bg);
        *bg = (Texture2D){0};
    }

    if (newImagePath != NULL && FileExists(newImagePath))
    {
        *bg = LoadTexture(newImagePath);
    }

    if (newImagePath == NULL)
        return;

    // Automatic BGM routing based on scene background
    if (strcmp(newImagePath, IMG_BG_TITLE) == 0)
    {
        PlayBgm(BGM_TITLE);
    }
    else if (strcmp(newImagePath, IMG_BG_GAMEOVER) == 0)
    {
        PlayBgm(BGM_GAMEOVER);
    }
    else if (strcmp(newImagePath, IMG_BG_SCAM_PHONE) == 0)
    {
        PlayBgm(BGM_SCAM);
    }
    else if (strcmp(newImagePath, IMG_BG_PREP_TABLE) == 0 ||
             strcmp(newImagePath, IMG_BG_REGISTER) == 0)
    {
        PlayBgm(BGM_MINIGAME);
    }
    else if (strcmp(newImagePath, IMG_BG_GROCERY) == 0 ||
             strcmp(newImagePath, IMG_BG_QUIZ_DESK) == 0)
    {
        PlayBgm(BGM_PLAYFUL);
    }
    else if (strcmp(newImagePath, IMG_BG_COUNTER) == 0 ||
             strcmp(newImagePath, IMG_BG_BRANCH) == 0 ||
             strcmp(newImagePath, IMG_BG_BRANCH_FRONT) == 0 ||
             strcmp(newImagePath, IMG_BG_DANTE_OFFICE) == 0 ||
             strcmp(newImagePath, IMG_BG_STOCKROOM) == 0)
    {
        if (currentDay == 29 || currentDay == 30)
            PlayBgm(BGM_REVEAL);
        else if (currentDay == 4 || currentDay == 10 || currentDay == 17 || currentDay == 23)
            PlayBgm(BGM_RUSH);
        else
            PlayBgm(BGM_WORK);
    }
    else if (strcmp(newImagePath, IMG_BG_JELO_DOOR) == 0)
    {
        PlayBgm(BGM_SAD);
    }
    else if (strcmp(newImagePath, IMG_BG_STREET_HOME) == 0 ||
             strcmp(newImagePath, IMG_BG_CARINDERIA) == 0 ||
             strcmp(newImagePath, IMG_BG_CAMPUS_HALLWAY) == 0 ||
             strcmp(newImagePath, IMG_BG_BEDROOM) == 0 ||
             strcmp(newImagePath, IMG_BG_STREET_FOOD) == 0 ||
             strcmp(newImagePath, IMG_BG_EVENT_VENUE) == 0 ||
             strcmp(newImagePath, IMG_BG_CLASSROOM) == 0 ||
             strcmp(newImagePath, IMG_BG_SIDEWALK) == 0)
    {
        if (currentDay == 27)
            PlayBgm(BGM_SAD);
        else
            PlayBgm(BGM_DAILY);
    }

    // Automatic Ambience routing based on scene background
    if (strcmp(newImagePath, IMG_BG_TITLE) == 0 ||
        strcmp(newImagePath, IMG_BG_GAMEOVER) == 0 ||
        strcmp(newImagePath, IMG_BG_ENDING) == 0)
    {
        PlayAmb(AMB_NONE);
    }
    else if (strcmp(newImagePath, IMG_BG_BEDROOM) == 0)
    {
        if (currentDay == 19 || currentDay == 21)
            PlayAmb(AMB_BEDROOM_NIGHT);
        else
            PlayAmb(AMB_BEDROOM_DAY);
    }
    else if (strcmp(newImagePath, IMG_BG_CAMPUS_HALLWAY) == 0 ||
             strcmp(newImagePath, IMG_BG_CLASSROOM) == 0)
    {
        PlayAmb(AMB_CAMPUS);
    }
    else if (strcmp(newImagePath, IMG_BG_CARINDERIA) == 0 ||
             strcmp(newImagePath, IMG_BG_FOOD_ZOBEL) == 0 ||
             strcmp(newImagePath, IMG_BG_FOOD_FC) == 0)
    {
        PlayAmb(AMB_CANTEEN);
    }
    else if (strcmp(newImagePath, IMG_BG_QUIZ_DESK) == 0 ||
             strcmp(newImagePath, IMG_BG_PREP_TABLE) == 0)
    {
        PlayAmb(AMB_DESK);
    }
    else if (strcmp(newImagePath, IMG_BG_EVENT_VENUE) == 0)
    {
        PlayAmb(AMB_EVENT);
    }
    else if (strcmp(newImagePath, IMG_BG_GROCERY) == 0)
    {
        PlayAmb(AMB_MARKET);
    }
    else if (strcmp(newImagePath, IMG_BG_DANTE_OFFICE) == 0)
    {
        PlayAmb(AMB_OFFICE);
    }
    else if (strcmp(newImagePath, IMG_BG_SCAM_PHONE) == 0)
    {
        PlayAmb(AMB_PHONE_NIGHT);
    }
    else if (strcmp(newImagePath, IMG_BG_COUNTER) == 0 ||
             strcmp(newImagePath, IMG_BG_BRANCH) == 0 ||
             strcmp(newImagePath, IMG_BG_FASTFOOD_MEAL) == 0)
    {
        PlayAmb(AMB_RESTAURANT);
    }
    else if (strcmp(newImagePath, IMG_BG_STOCKROOM) == 0)
    {
        PlayAmb(AMB_STOCKROOM);
    }
    else if (strcmp(newImagePath, IMG_BG_BRANCH_FRONT) == 0 ||
             strcmp(newImagePath, IMG_BG_SIDEWALK) == 0 ||
             strcmp(newImagePath, IMG_BG_JELO_DOOR) == 0)
    {
        PlayAmb(AMB_STREET_FRONT);
    }
    else if (strcmp(newImagePath, IMG_BG_STREET_HOME) == 0)
    {
        PlayAmb(AMB_STREET_MORNING);
    }
    else if (strcmp(newImagePath, IMG_BG_STREET_FOOD) == 0)
    {
        PlayAmb(AMB_STREETFOOD);
    }
    else if (strcmp(newImagePath, IMG_BG_TRANSPO_JEEP) == 0 ||
             strcmp(newImagePath, IMG_BG_TRANSPO_BUS) == 0 ||
             strcmp(newImagePath, IMG_BG_TRANSPO_ANGKAS) == 0)
    {
        PlayAmb(AMB_WIND_CITY);
    }
}

void SetBackgroundTint(Color tint)
{
    currentBgTint = tint;
}

void SetSceneLayers(bool blackSUV, bool phoneFrame)
{
    showBlackSUVLayer = blackSUV;
    showPhoneFrameLayer = phoneFrame;
}

// Draws the active background stretched to 1200x700, plus any active tint & transparent PNG layers
void DrawCurrentBackground(void)
{
    if (currentBg.id > 0)
    {
        Rectangle source = {0.0f, 0.0f, (float)currentBg.width, (float)currentBg.height};
        Rectangle dest = {0.0f, 0.0f, (float)SCREEN_WIDTH, (float)SCREEN_HEIGHT};
        DrawTexturePro(currentBg, source, dest, (Vector2){0.0f, 0.0f}, 0.0f, currentBgTint);
    }
    else
    {
        // Fallback theme gradient/base when placeholder image hasn't been added yet
        DrawRectangleGradientV(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, DARKBLUE, BLACK);
    }

    if (showBlackSUVLayer && layerBlackSUV.id > 0)
    {
        Rectangle src = {0.0f, 0.0f, (float)layerBlackSUV.width, (float)layerBlackSUV.height};
        Rectangle dst = {0.0f, 0.0f, (float)SCREEN_WIDTH, (float)SCREEN_HEIGHT};
        DrawTexturePro(layerBlackSUV, src, dst, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
    }

    if (showPhoneFrameLayer && layerPhoneFrame.id > 0)
    {
        Rectangle src = {0.0f, 0.0f, (float)layerPhoneFrame.width, (float)layerPhoneFrame.height};
        Rectangle dst = {0.0f, 0.0f, (float)SCREEN_WIDTH, (float)SCREEN_HEIGHT};
        DrawTexturePro(layerPhoneFrame, src, dst, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
    }
}

// Custom clickable button with hover highlight and centered label
bool DrawMenuButton(int x, int y, int width, int height, const char *text)
{
    Vector2 mousePos = GetMousePosition();
    bool isHovered = (mousePos.x >= x && mousePos.x <= x + width &&
                      mousePos.y >= y && mousePos.y <= y + height);

    if (isHovered)
    {
        // Unique button ID from position so hover sound ticks once per button
        frameHoveredButtonId = (x * 1000) + y + 1;
    }

    DrawRectangle(x, y, width, height, isHovered ? MAROON : DARKGRAY);
    DrawRectangleLines(x, y, width, height, WHITE);

    int textWidth = MeasureText(text, 18);
    DrawText(text, x + (width - textWidth) / 2, y + (height - 18) / 2, 18, WHITE);

    if (isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        PlaySfxSafe(gameAudio.sfxClick);
        return true;
    }
    return false;
}

// Top HUD bar showing Money, Energy, Happiness, and Savings Target progress
void displayStatus(struct Player player)
{
    DrawRectangle(0, 0, SCREEN_WIDTH, 60, Fade(DARKGRAY, 0.95f));
    DrawRectangleLines(0, 0, SCREEN_WIDTH, 60, MAROON);

    char dayText[32];
    char moneyText[64];
    char energyText[64];
    char happyText[64];
    char goalText[64];

    if (currentDay >= 1 && currentDay <= 30)
        snprintf(dayText, sizeof(dayText), "Day %d/30", currentDay);
    else
        snprintf(dayText, sizeof(dayText), "Day -/30");

    snprintf(moneyText, sizeof(moneyText), "Money: PHP %d", player.money);
    snprintf(energyText, sizeof(energyText), "Energy: %d/100", player.energy);
    snprintf(happyText, sizeof(happyText), "Happiness: %d/100", player.happiness);
    snprintf(goalText, sizeof(goalText), "Goal: PHP %d/%d", player.money, SAVINGS_TARGET);

    DrawText(dayText, 110 - MeasureText(dayText, 17) / 2, 21, 17, SKYBLUE);
    DrawText(moneyText, 315 - MeasureText(moneyText, 17) / 2, 21, 17, GREEN);
    DrawText(energyText, 565 - MeasureText(energyText, 17) / 2, 21, 17, ORANGE);
    DrawText(happyText, 815 - MeasureText(happyText, 17) / 2, 21, 17, PINK);
    DrawText(goalText, 1065 - MeasureText(goalText, 17) / 2, 21, 17, GOLD);
}

// Full-screen fade-in / hold / fade-out day title card from realraylibgame.c,
// expanded with titles for all 30 days of budget_battle.c.
void showDayTransition(int day)
{
    const char *subtitles[30] = {
        "First Day of College",    // Day 1
        "Job Application",         // Day 2
        "First Training Shift",    // Day 3
        "Handling Orders",         // Day 4
        "Salary Discussion",       // Day 5
        "Weekend Opportunity",     // Day 6
        "First Week",              // Day 7
        "Cashier Debut",           // Day 8
        "School Expenses",         // Day 9
        "Busy Shift",              // Day 10
        "Group Project",           // Day 11
        "Treat Yourself",          // Day 12
        "Second Weekend",          // Day 13
        "Sunday Reset",            // Day 14
        "Mid-Month Report",        // Day 15
        "Group Project Deadline",  // Day 16
        "Busy Shift",              // Day 17
        "School Activity",         // Day 18
        "Unexpected Expense",      // Day 19
        "Saturday Reset",          // Day 20
        "Sunday Reflection",       // Day 21
        "Exam Preparation",        // Day 22
        "Busy Workday",            // Day 23
        "School Deadline",         // Day 24
        "Savings Check",           // Day 25
        "Exam Day",                // Day 26
        "Jelo's Confession",       // Day 27
        "Sunday Recovery",         // Day 28
        "The Audit",               // Day 29
        "The Final Day"            // Day 30
    };

    char dayText[20];
    char counterText[30];
    snprintf(dayText, sizeof(dayText), "DAY %d", day);
    snprintf(counterText, sizeof(counterText), "%d of 30", day);

    const char *subtitle = (day >= 1 && day <= 30) ? subtitles[day - 1] : "";

    const float fadeIn = 0.75f;
    const float hold = 1.4f;
    const float fadeOut = 0.75f;
    const float total = fadeIn + hold + fadeOut;
    float timer = 0.0f;

    while (IsKeyDown(KEY_ENTER) || IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        if (WindowShouldClose())
        {
            if (currentBg.id > 0)
                UnloadTexture(currentBg);
            CloseWindow();
            exit(0);
        }
        PollInputEvents();
    }

    while (timer < total)
    {
        UpdateGameAudio();
        if (WindowShouldClose())
        {
            if (currentBg.id > 0)
                UnloadTexture(currentBg);
            CloseWindow();
            exit(0);
        }

        timer += GetFrameTime();

        if (IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            break;

        float alpha;
        if (timer < fadeIn)
            alpha = timer / fadeIn;
        else if (timer < fadeIn + hold)
            alpha = 1.0f;
        else
            alpha = 1.0f - (timer - fadeIn - hold) / fadeOut;

        if (alpha < 0.0f)
            alpha = 0.0f;
        if (alpha > 1.0f)
            alpha = 1.0f;

        BeginDrawing();
        ClearBackground(BLACK);

        int dayWidth = MeasureText(dayText, 120);
        int subWidth = MeasureText(subtitle, 28);
        int counterWidth = MeasureText(counterText, 22);
        int lineWidth = 420;

        DrawText(dayText, (SCREEN_WIDTH - dayWidth) / 2, 230, 120, Fade(GOLD, alpha));
        DrawRectangle((SCREEN_WIDTH - lineWidth) / 2, 368, lineWidth, 3, Fade(MAROON, alpha));
        DrawText(subtitle, (SCREEN_WIDTH - subWidth) / 2, 395, 28, Fade(WHITE, alpha));
        DrawText(counterText, (SCREEN_WIDTH - counterWidth) / 2, 445, 22, Fade(GRAY, alpha));

        EndDrawing();
    }
}

// Helper that wraps long dialogue strings cleanly across lines inside the 1100px box
static void DrawWrappedText(const char *text, int x, int y, int maxWidth, int fontSize, int lineHeight, Color color)
{
    if (text == NULL || text[0] == '\0')
        return;

    char buffer[1024];
    snprintf(buffer, sizeof(buffer), "%s", text);

    char line[512] = "";
    char candidate[512] = "";
    int currentY = y;

    char *token = strtok(buffer, " ");
    while (token != NULL)
    {
        if (line[0] == '\0')
        {
            snprintf(candidate, sizeof(candidate), "%s", token);
        }
        else
        {
            snprintf(candidate, sizeof(candidate), "%s %s", line, token);
        }

        if (MeasureText(candidate, fontSize) <= maxWidth)
        {
            snprintf(line, sizeof(line), "%s", candidate);
        }
        else
        {
            DrawText(line, x, currentY, fontSize, color);
            currentY += lineHeight;
            snprintf(line, sizeof(line), "%s", token);
        }
        token = strtok(NULL, " ");
    }

    if (line[0] != '\0')
    {
        DrawText(line, x, currentY, fontSize, color);
    }
}

// speaker image ----------------------------------------------------------------------------------------------------------
static Texture2D GetSpeakerSprite(const char speaker[])
{
    Texture2D empty = {0};
    if (speaker == NULL || speaker[0] == '\0')
        return empty;

    // Narrator or phone-only voice has no character on screen
    if (strcmp(speaker, "Narrator") == 0 || strcmp(speaker, "Papa") == 0)
        return empty;

    // Player (since speaker is passed as player->name)
    if (currentPlayer != NULL && strcmp(speaker, currentPlayer->name) == 0)
        return charSprites.player;

    if (strcmp(speaker, "Jelo") == 0)
        return charSprites.jelo;
    if (strcmp(speaker, "Mika") == 0)
        return charSprites.mika;
    if (strcmp(speaker, "Sir Dante") == 0)
        return charSprites.sirDante;
    if (strcmp(speaker, "Nanay") == 0)
        return charSprites.nanay;
    if (strcmp(speaker, "Professor") == 0)
        return charSprites.professor;
    if (strcmp(speaker, "Renz") == 0)
        return charSprites.renz;
    if (strcmp(speaker, "Mr. Villareal") == 0)
        return charSprites.villareal;
    if (strcmp(speaker, "Customer") == 0)
        return charSprites.customer;

    return empty;
}

static bool IsNonPartnerSpeaker(const char speaker[])
{
    if (speaker == NULL || speaker[0] == '\0')
        return true;
    if (strcmp(speaker, "Narrator") == 0 || strcmp(speaker, "Papa") == 0)
        return true;
    if (currentPlayer != NULL && strcmp(speaker, currentPlayer->name) == 0)
        return true;
    return false;
}

static const char *GetSpeakerPlaceholderPath(const char speaker[])
{
    if (speaker == NULL || speaker[0] == '\0')
        return "";
    if (currentPlayer != NULL && strcmp(speaker, currentPlayer->name) == 0)
        return IMG_CHAR_PLAYER;
    if (strcmp(speaker, "Jelo") == 0)
        return IMG_CHAR_JELO;
    if (strcmp(speaker, "Mika") == 0)
        return IMG_CHAR_MIKA;
    if (strcmp(speaker, "Sir Dante") == 0)
        return IMG_CHAR_SIR_DANTE;
    if (strcmp(speaker, "Nanay") == 0)
        return IMG_CHAR_NANAY;
    if (strcmp(speaker, "Professor") == 0)
        return IMG_CHAR_PROFESSOR;
    if (strcmp(speaker, "Renz") == 0)
        return IMG_CHAR_RENZ;
    if (strcmp(speaker, "Mr. Villareal") == 0)
        return IMG_CHAR_VILLAREAL;
    return "";
}

// Draws a character portrait in either the LEFT slot or RIGHT slot above the dialogue box.
// - If the PNG file is loaded (sprite.id > 0), it draws the image cleanly covering that side.
// - If the PNG file is not added yet, it draws a clear labeled placeholder box so you can see
//   who is standing on the left/right and which file path to drop in.
// - When isActive is true (their turn to speak), they appear bright & forward;
//   when isActive is false (listening), they appear slightly dimmed.
static void DrawPortraitSlot(Texture2D sprite, const char *label, const char *assetPath,
                             float slotCenterX, float dialogueTopY, bool isActive)
{
    // Covers the left or right portion cleanly from the top HUD down to the dialogue box (y = 470)
    const float maxW = 520.0f; 
    const float maxH = 560.0f;

    if (sprite.id > 0)
    {
        float scale = maxW / (float)sprite.width;
        if ((float)sprite.height * scale > maxH)
        {
            scale = maxH / (float)sprite.height;
        }

        float drawW = (float)sprite.width * scale;
        float drawH = (float)sprite.height * scale;
        float drawX = slotCenterX - (drawW * 0.5f);
        float yOffset = 190.0f; // Increase to push lower, decrease (or use negative) to raise
        float drawY = dialogueTopY - drawH + yOffset;

        // Active speaker is full brightness; listener is slightly dimmed so turns are obvious
        Color tint = isActive ? WHITE : (Color){140, 140, 140, 210};

        Rectangle src = {0.0f, 0.0f, (float)sprite.width, (float)sprite.height};
        Rectangle dst = {drawX, drawY, drawW, drawH};
        DrawTexturePro(sprite, src, dst, (Vector2){0.0f, 0.0f}, 0.0f, tint);
    }
    else
    {
        // Visual placeholder box until you drop the PNG into assets/chars/
        float boxW = 280.0f;
        float boxH = 340.0f;
        float boxX = slotCenterX - (boxW * 0.5f);
        float boxY = dialogueTopY - boxH;

        Color fill = isActive ? Fade(DARKBLUE, 0.78f) : Fade(DARKGRAY, 0.55f);
        Color border = isActive ? GOLD : GRAY;

        DrawRectangle((int)boxX, (int)boxY, (int)boxW, (int)boxH, fill);
        DrawRectangleLines((int)boxX, (int)boxY, (int)boxW, (int)boxH, border);

        const char *tag = isActive ? "[SPEAKING]" : "[LISTENING]";
        int tagW = MeasureText(tag, 16);
        int nameW = MeasureText(label, 22);
        int pathW = MeasureText(assetPath, 13);

        DrawText(tag, (int)(slotCenterX - tagW * 0.5f), (int)(boxY + 25), 16, isActive ? GOLD : LIGHTGRAY);
        DrawText(label, (int)(slotCenterX - nameW * 0.5f), (int)(boxY + 145), 22, isActive ? WHITE : LIGHTGRAY);
        DrawText(assetPath, (int)(slotCenterX - pathW * 0.5f), (int)(boxY + 185), 13, SKYBLUE);
    }
}

// Automatically places the Player on the LEFT and the conversation partner on the RIGHT,
// highlighting whoever has the current turn to speak.
static void DrawConversationPortraits(const char speaker[])
{
    const float dialogueTopY = 470.0f;
    const float leftCenterX  = 235.0f; // Covers left side of screen
    const float rightCenterX = 965.0f; // Covers right side of screen

    bool playerSpeaking  = (currentPlayer != NULL && speaker != NULL && strcmp(speaker, currentPlayer->name) == 0);
    bool partnerSpeaking = !IsNonPartnerSpeaker(speaker);

    if (partnerSpeaking)
    {
        snprintf(lastPartnerSpeaker, sizeof(lastPartnerSpeaker), "%s", speaker);
    }

    const char *partnerName = partnerSpeaking ? speaker : lastPartnerSpeaker;
    bool hasPartner = (partnerName != NULL && partnerName[0] != '\0');

    // LEFT SLOT: Player (shown whenever Player is speaking OR conversing with a partner)
    if (playerSpeaking || hasPartner)
    {
        const char *pName = (currentPlayer != NULL && currentPlayer->name[0] != '\0') ? currentPlayer->name : "Player";
        DrawPortraitSlot(charSprites.player, pName, IMG_CHAR_PLAYER,
                         leftCenterX, dialogueTopY, playerSpeaking);
    }

    // RIGHT SLOT: Conversation Partner (Jelo, Mika, Sir Dante, Nanay, etc.)
    if (hasPartner)
    {
        Texture2D partnerSprite = GetSpeakerSprite(partnerName);
        const char *partnerPath = GetSpeakerPlaceholderPath(partnerName);
        DrawPortraitSlot(partnerSprite, partnerName, partnerPath,
                         rightCenterX, dialogueTopY, partnerSpeaking);
    }
}

// Raylib dialogue box with word-wrapping; advance with ENTER or mouse click
void showDialogue(const char speaker[], const char dialogue[])
{
    PlaySfxSafe(gameAudio.sfxTextBlip);

    while (IsKeyDown(KEY_ENTER) || IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        PollInputEvents();
        if (WindowShouldClose())
        {
            if (currentBg.id > 0)
                UnloadTexture(currentBg);
            CloseWindow();
            exit(0);
        }
    }

    while (true)
    {
        UpdateGameAudio();
        if (WindowShouldClose())
        {
            if (currentBg.id > 0)
                UnloadTexture(currentBg);
            CloseWindow();
            exit(0);
        }

        if (IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            break;
        }

        BeginDrawing();
        ClearBackground(BLACK);
        DrawCurrentBackground();
        if (currentPlayer != NULL)
            displayStatus(*currentPlayer);

        DrawConversationPortraits(speaker);

        DrawRectangle(50, 470, 1100, 195, Fade(BLACK, 0.88f));
        DrawRectangleLines(50, 470, 1100, 195, WHITE);

        DrawText(speaker, 80, 492, 24, GOLD);
        DrawWrappedText(dialogue, 80, 532, 1040, 20, 26, WHITE);
        DrawText("[Press ENTER or Click to continue]", 850, 635, 15, LIGHTGRAY);

        EndDrawing();
    }

    while (IsKeyDown(KEY_ENTER) || IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        PollInputEvents();
    }
}

// Interactive Raylib choice screen (supports clicking buttons or pressing number keys 1..optionCount)
int showChoicePrompt(const char prompt[], const char *options[], int optionCount)
{
    while (IsKeyDown(KEY_ENTER) || IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        PollInputEvents();
        if (WindowShouldClose())
        {
            if (currentBg.id > 0)
                UnloadTexture(currentBg);
            CloseWindow();
            exit(0);
        }
    }

    int selected = 0;
    int boxHeight = 60 + optionCount * 62;
    int boxY = 135;

    while (selected == 0)
    {
        UpdateGameAudio();
        if (WindowShouldClose())
        {
            if (currentBg.id > 0)
                UnloadTexture(currentBg);
            CloseWindow();
            exit(0);
        }

        for (int i = 0; i < optionCount && i < 9; i++)
        {
            if (IsKeyPressed(KEY_ONE + i) || IsKeyPressed(KEY_KP_1 + i))
            {
                PlaySfxSafe(gameAudio.sfxClick);
                selected = i + 1;
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);
        DrawCurrentBackground();
        if (currentPlayer != NULL)
            displayStatus(*currentPlayer);

        DrawRectangle(140, boxY, 920, boxHeight, Fade(BLACK, 0.88f));
        DrawRectangleLines(140, boxY, 920, boxHeight, GOLD);

        DrawWrappedText(prompt, 170, boxY + 20, 860, 22, 26, GOLD);

        for (int i = 0; i < optionCount; i++)
        {
            int btnY = boxY + 62 + i * 60;
            char label[256];
            snprintf(label, sizeof(label), "[%d] %s", i + 1, options[i]);
            if (DrawMenuButton(210, btnY, 780, 46, label))
            {
                selected = i + 1;
            }
        }

        EndDrawing();
    }

    while (IsKeyDown(KEY_ENTER) || IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        PollInputEvents();
    }

    return selected;
}

// Displays feedback, mini-game results, or financial reports inside Raylib
void showNoticeScreen(const char title[], const char message[], Color accentColor)
{
    if (title != NULL)
    {
        if (strstr(title, "COMPLETE") != NULL)
        {
            PlaySfxSafe(gameAudio.sfxDayComplete);
        }
        else if (strstr(title, "SAVED") != NULL)
        {
            PlaySfxSafe(gameAudio.sfxSave);
        }
    }

    while (IsKeyDown(KEY_ENTER) || IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        PollInputEvents();
        if (WindowShouldClose())
        {
            if (currentBg.id > 0)
                UnloadTexture(currentBg);
            CloseWindow();
            exit(0);
        }
    }

    while (true)
    {
        UpdateGameAudio();
        if (WindowShouldClose())
        {
            if (currentBg.id > 0)
                UnloadTexture(currentBg);
            CloseWindow();
            exit(0);
        }

        if (IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            break;
        }

        BeginDrawing();
        ClearBackground(BLACK);
        DrawCurrentBackground();
        if (currentPlayer != NULL)
            displayStatus(*currentPlayer);

        DrawRectangle(110, 120, 980, 470, Fade(BLACK, 0.90f));
        DrawRectangleLines(110, 120, 980, 470, accentColor);

        int titleW = MeasureText(title, 30);
        DrawText(title, (SCREEN_WIDTH - titleW) / 2, 148, 30, accentColor);
        DrawRectangle(200, 190, 800, 2, accentColor);

        DrawWrappedText(message, 150, 215, 900, 19, 25, WHITE);
        DrawText("[Press ENTER or Click to continue]", 830, 558, 15, LIGHTGRAY);

        EndDrawing();
    }

    while (IsKeyDown(KEY_ENTER) || IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        PollInputEvents();
    }
}

// ============================================================================
// STAT & ECONOMY FUNCTIONS
// ============================================================================
void updateMoney(struct Player *player, int amount)
{
    player->money += amount;
    if (amount > 0)
    {
        player->totalEarnings += amount;
        // Shift pay, bonus, Jelo repayment, or major money gain (exclude daily allowance notice unless desired)
        if (amount != DAILY_ALLOWANCE)
        {
            PlaySfxSafe(gameAudio.sfxMoneyGain);
        }
        else
        {
            PlaySfxSafe(gameAudio.sfxCoin);
        }
    }
}

void updateEnergy(struct Player *player, int amount)
{
    player->energy += amount;
    if (player->energy > 100)
        player->energy = 100;
    if (player->energy < 0)
        player->energy = 0;

    if (player->energy < 40 && amount < 0 && !lowEnergyWarned)
    {
        PlaySfxSafe(gameAudio.sfxLowEnergy);
        lowEnergyWarned = true;
    }
    else if (player->energy >= 40)
    {
        lowEnergyWarned = false;
    }
}

void updateHappiness(struct Player *player, int amount)
{
    player->happiness += amount;
    if (player->happiness > 100)
        player->happiness = 100;
    if (player->happiness < 0)
        player->happiness = 0;

    if (player->happiness < 40 && amount < 0 && !lowHappyWarned)
    {
        PlaySfxSafe(gameAudio.sfxLowHappy);
        lowHappyWarned = true;
    }
    else if (player->happiness >= 40)
    {
        lowHappyWarned = false;
    }
}

int spendMoney(struct Player *player, int amount)
{
    if (amount <= 0 || player->money < amount)
        return 0;

    player->money -= amount;
    player->totalExpenses += amount;
    PlaySfxSafe(gameAudio.sfxCoin);
    return 1;
}

void loseMoney(struct Player *player, int amount)
{
    if (amount <= 0)
        return;

    if (player->money < amount)
    {
        amount = player->money;
    }
    player->money -= amount;
    player->totalExpenses += amount;
    PlaySfxSafe(gameAudio.sfxMoneyLoss);
}

// ============================================================================
// 30-DAY GAME LOOP
// ============================================================================
void startGame(struct Player *player)
{
    currentPlayer = player;
    char noticeBuf[512];

    for (int day = 1; day <= 30; day++)
    {
        currentDay = day;
        player->workedToday = 0;
        updateMoney(player, DAILY_ALLOWANCE);

        showDayTransition(day);

        snprintf(noticeBuf, sizeof(noticeBuf),
                 "Daily allowance received: +PHP %d\nCurrent Money: PHP %d | Energy: %d/100 | Happiness: %d/100",
                 DAILY_ALLOWANCE, player->money, player->energy, player->happiness);
        showNoticeScreen("NEW DAY ALLOWANCE", noticeBuf, GOLD);

        if (day == 1) day1Story(player);
        else if (day == 2) day2Story(player);
        else if (day == 3) day3Story(player);
        else if (day == 4) day4Story(player);
        else if (day == 5) day5Story(player);
        else if (day == 6) day6Story(player);
        else if (day == 7) day7Story(player);
        else if (day == 8) day8Story(player);
        else if (day == 9) day9Story(player);
        else if (day == 10) day10Story(player);
        else if (day == 11) day11Story(player);
        else if (day == 12) day12Story(player);
        else if (day == 13) day13Story(player);
        else if (day == 14) day14Story(player);
        else if (day == 15) day15Story(player);
        else if (day == 16) day16Story(player);
        else if (day == 17) day17Story(player);
        else if (day == 18) day18Story(player);
        else if (day == 19) day19Story(player);
        else if (day == 20) day20Story(player);
        else if (day == 21) day21Story(player);
        else if (day == 22) day22Story(player);
        else if (day == 23) day23Story(player);
        else if (day == 24) day24Story(player);
        else if (day == 25) day25Story(player);
        else if (day == 26) day26Story(player);
        else if (day == 27) day27Story(player);
        else if (day == 28) day28Story(player);
        else if (day == 29) day29Story(player);
        else if (day == 30) day30Story(player);

        if (day > 1)
        {
            if (spendMoney(player, DAILY_UPKEEP))
            {
                updateEnergy(player, 8);
                snprintf(noticeBuf, sizeof(noticeBuf),
                         "Daily meals and fare: -PHP %d\nRested overnight: +8 Energy.",
                         DAILY_UPKEEP);
                showNoticeScreen("END OF DAY SUMMARY", noticeBuf, SKYBLUE);
            }
            else
            {
                updateEnergy(player, -10);
                updateHappiness(player, -10);
                showNoticeScreen("END OF DAY SUMMARY",
                                 "You couldn't afford proper meals today...\n-10 Energy, -10 Happiness.",
                                 RED);
            }
        }

        updateHappiness(player, -3);

        if (player->energy <= 0 || player->happiness <= 0)
        {
            ChangeBackground(&currentBg, IMG_BG_GAMEOVER);
            PlaySfxSafe(gameAudio.sfxGameover);
            char gameOverMsg[256] = "Your 30-day challenge has ended.\n";
            if (player->energy <= 0)
                strcat(gameOverMsg, "- You ran out of energy!\n");
            if (player->happiness <= 0)
                strcat(gameOverMsg, "- You lost all your happiness!\n");
            showNoticeScreen("GAME OVER", gameOverMsg, RED);
            return;
        }

        if ((day % 7 == 6 || day % 7 == 0) &&
            player->isHired == 1 &&
            player->trainingCompleted == 1 &&
            day != 6 && day != 13)
        {
            weekendChoice(player);
        }

        if (player->energy <= 0 || player->happiness <= 0)
        {
            ChangeBackground(&currentBg, IMG_BG_GAMEOVER);
            char gameOverMsg[256] = "Your 30-day challenge has ended.\n";
            if (player->energy <= 0)
                strcat(gameOverMsg, "- You ran out of energy!\n");
            if (player->happiness <= 0)
                strcat(gameOverMsg, "- You lost all your happiness!\n");
            showNoticeScreen("GAME OVER", gameOverMsg, RED);
            return;
        }

        if (day % 7 == 0)
        {
            weeklyReport(player, day);
        }
    }

    showEnding(player);
}

// ============================================================================
// DAY 1: FIRST DAY OF COLLEGE
// ============================================================================
void day1Story(struct Player *player)
{
    char message[160];
    ChangeBackground(&currentBg, IMG_BG_STREET_HOME);

    showDialogue("Narrator",
                 "[6:30 AM - NEAR YOUR HOME] Naka-uniform ka, naka-backpack, at may PHP 250 sa bulsa na galing pa sa tinda ni nanay. Hindi 'yan baon. Pang-survive 'yan.");

    showDialogue(player->name,
                 "First day sa TUP Manila. Sana this time hindi puro problema. Kasi kapag may problema, wala akong pang-solve.");

    ChangeBackground(&currentBg, IMG_BG_CAMPUS_HALLWAY);

    showDialogue("Narrator",
                 "May biglang umakbay sa'yo. Amoy pabango. Mahal na pabango.");

    snprintf(message, sizeof(message),
             "Uy uy uy! Ikaw si %s, diba? Nakita ko pangalan mo sa group chat. Same block tayo, sheesh!",
             player->name);
    showDialogue("Jelo", message);

    showDialogue(player->name, "Ah... oo? Sino ka ulit?");
    showDialogue("Jelo", "Jelo. Ngl, lowkey kinakabahan ako today pero fake it till we make it, diba? Tara, kain muna tayo before class.");
    showDialogue(player->name, "Ngayon agad? Kakababa ko lang ng jeep, pawis pa 'ko.");
    showDialogue("Jelo", "Breakfast is the most important meal of the day, bro. Tsaka libre mo?");
    showDialogue(player->name, "Pare, first day pa lang, uutang ka na agad?");
    showDialogue("Jelo", "HAHAHA charot! Wala rin akong pera. Pang-porma lang 'to. Walang laman 'tong wallet, puro resibo.");
    showDialogue(player->name, "Grabe ka. Sige na nga. Tara, kain.");

    breakfastChoice(player);

    showDialogue("Jelo", "Busog ka na? Ayun. Ngayon, paano tayo papunta sa school? Bet ko sana Angkas pero, you know, wallet things.");

    transportationChoice(player);

    ChangeBackground(&currentBg, IMG_BG_CAMPUS_HALLWAY);

    showDialogue("Narrator", "Pagdating sa TUP Manila, siksikan na ang mga estudyante papunta sa kani-kanilang room.");
    showDialogue(player->name, "Pare, 'wag tayong ma-late. Baka ako pa ang unang ma-bad shot sa prof.");
    showDialogue("Jelo", "Chill! Kabisado ko na shortcuts dito. Main character energy lang, sundan mo 'ko.");

    ChangeBackground(&currentBg, IMG_BG_CLASSROOM);

    showDialogue("Narrator", "Pagdating sa classroom, pumasok ang professor at nagsimula ang first class ng semester.");
    showDialogue("Professor", "Good morning. This semester, projects, deadlines, and expenses will test you. Choose your priorities wisely.");
    showDialogue(player->name, "'Expenses will test you'. Sir, parang may nakakaalam ng bank account ko.");
    showDialogue("Narrator", "Natapos ang unang klase. Pagod ka na agad, at hindi pa nagsisimula ang totoong laban.");
    showDialogue("Jelo", "Bro, may alam akong hiring malapit dito. Fast-food branch. Suki ako doon. May conyo na crew doon, si Mika. Mabait 'yon, ngl, pero lowkey scary kapag nagagalit.");
    showDialogue(player->name, "Hiring? Kahit student?");
    showDialogue("Jelo", "Bet na bet 'yan, diba? Part-time. At least may sariling pera ka, hindi puro tinda ni nanay.");
    showDialogue(player->name, "Sige. Bukas, subukan ko. Kailangan ko rin talagang kumita.");

    ChangeBackground(&currentBg, IMG_BG_BEDROOM);

    showDialogue("Narrator", "Pauwi ka na, iniisip ang tuition, pamasahe, at ang trabahong baka magbago ng lahat.");
    showNoticeScreen("DAY 1 COMPLETE", "First day of college wrapped up. Tomorrow: Job Application!", GOLD);
}

void breakfastChoice(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_CHOICE);
    const char *options[] = {
        "Zobel student meal - PHP 45 (+10 Energy)",
        "Fast-food meal - PHP 100 (+20 Energy, +5 Happiness)",
        "SM Manila foodcourt meal - PHP 150 (+25 Energy, +10 Happiness)",
        "Skip breakfast - PHP 0 (-10 Energy, -10 Happiness)"};

    char prompt[160];
    bool completed = false;

    while (!completed)
    {
        snprintf(prompt, sizeof(prompt),
                 "Jelo: Bro, gutom na ako. Ano'ng trip mong breakfast? (Money: PHP %d)",
                 player->money);
        int choice = showChoicePrompt(prompt, options, 4);

        if (choice == 1)
        {
            ChangeBackground(&currentBg, IMG_BG_FOOD_ZOBEL);
            if (spendMoney(player, 45))
            {
                updateEnergy(player, 10);
                showNoticeScreen("BREAKFAST", "You bought a Zobel student meal. (-PHP 45, +10 Energy)", GREEN);
                completed = true;
            }
            else
            {
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money! Choose another meal.", RED);
            }
        }
        else if (choice == 2)
        {
            ChangeBackground(&currentBg, IMG_BG_FASTFOOD_MEAL);
            if (spendMoney(player, 100))
            {
                updateEnergy(player, 20);
                updateHappiness(player, 5);
                showNoticeScreen("BREAKFAST", "You bought a fast-food meal. (-PHP 100, +20 Energy, +5 Happiness)", GREEN);
                completed = true;
            }
            else
            {
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money! Choose another meal.", RED);
            }
        }
        else if (choice == 3)
        {
            ChangeBackground(&currentBg, IMG_BG_FOOD_FC);
            if (spendMoney(player, 150))
            {
                updateEnergy(player, 25);
                updateHappiness(player, 10);
                showNoticeScreen("BREAKFAST", "You bought an SM Manila foodcourt meal. (-PHP 150, +25 Energy, +10 Happiness)", GREEN);
                completed = true;
            }
            else
            {
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money! Choose another meal.", RED);
            }
        }
        else if (choice == 4)
        {
            ChangeBackground(&currentBg, IMG_BG_FOOD_SKIP);
            updateEnergy(player, -10);
            updateHappiness(player, -10);
            showNoticeScreen("BREAKFAST", "You skipped breakfast. (-10 Energy, -10 Happiness)", ORANGE);
            completed = true;
        }
    }
}

void transportationChoice(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_CHOICE);
    const char *options[] = {
        "Walk - PHP 0 (-10 Energy, -3 Happiness)",
        "Jeepney - PHP 15 (-5 Energy)",
        "Bus / Modern Jeep - PHP 25 (-2 Energy, aircon!)",
        "Angkas - PHP 70 (+3 Happiness, presko)"};

    char prompt[160];
    bool completed = false;

    while (!completed)
    {
        snprintf(prompt, sizeof(prompt),
                 "Jelo: Bro, paano tayo papunta sa school? (Money: PHP %d)",
                 player->money);
        int choice = showChoicePrompt(prompt, options, 4);

        if (choice == 1)
        {
            ChangeBackground(&currentBg, IMG_BG_SIDEWALK);
            updateEnergy(player, -10);
            updateHappiness(player, -3);
            showNoticeScreen("COMMUTE", "Naglakad ka. Pawis, pero buo pa ang pera mo.", ORANGE);
            completed = true;
        }
        else if (choice == 2)
        {
            ChangeBackground(&currentBg, IMG_BG_TRANSPO_JEEP);
            if (spendMoney(player, 15))
            {
                updateEnergy(player, -5);
                showNoticeScreen("COMMUTE", "Sumakay ka ng jeep. 'Bayad po!' moment. (-PHP 15)", GREEN);
                completed = true;
            }
            else
            {
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money! Choose another option.", RED);
            }
        }
        else if (choice == 3)
        {
            ChangeBackground(&currentBg, IMG_BG_TRANSPO_BUS);
            if (spendMoney(player, 25))
            {
                updateEnergy(player, -2);
                showNoticeScreen("COMMUTE", "Sumakay ka ng bus. Malamig, kumportable. (-PHP 25)", GREEN);
                completed = true;
            }
            else
            {
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money! Choose another option.", RED);
            }
        }
        else if (choice == 4)
        {
            ChangeBackground(&currentBg, IMG_BG_TRANSPO_ANGKAS);
            if (spendMoney(player, 70))
            {
                updateHappiness(player, 3);
                showNoticeScreen("COMMUTE", "Nag-Angkas ka. Mahal, pero ang bilis at ang lamig ng hangin. (-PHP 70)", GREEN);
                completed = true;
            }
            else
            {
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money! Choose another option.", RED);
            }
        }
    }
}

// ============================================================================
// DAY 2: JOB APPLICATION & ORDER CHECKING MINI-GAME
// ============================================================================
void day2Story(struct Player *player)
{
    char message[180];
    ChangeBackground(&currentBg, IMG_BG_BRANCH_FRONT);

    showDialogue("Narrator",
                 "Hapon na. Nakatayo ka sa harap ng fast-food branch, hawak ang resume na pinrint mo sa computer shop. PHP 5 per page. Dalawa 'yon, kasi nagkamali ka sa una.");
    showDialogue(player->name,
                 "Sana matanggap ako. Kasi kung hindi, ako na ang susunod na papasok sa 'budget meal' lifestyle.");
    showDialogue("Jelo",
                 "Chill lang, bro. Just be yourself. Basta 'wag mong sabihin na wala kang experience sa lahat. HAHAHA!");
    showDialogue(player->name,
                 "Loko ka. Sige, pasok na tayo.");

    ChangeBackground(&currentBg, IMG_BG_BRANCH);
    PlaySfxSafe(gameAudio.sfxDoorBell);

    showDialogue("Narrator",
                 "Sa loob, may babaeng crew na nag-aayos ng mga tray. Naka-uniform, naka-ponytail. Pero ang sapatos niya, bagong-bago at mukhang mamahalin. Bago mo pa matanong, itinago niya ang paa niya sa likod ng counter.");
    showDialogue("Jelo",
                 "Mika! May ipapakilala ako sa'yo. Siya 'yung friend kong naghahanap ng work.");

    snprintf(message, sizeof(message),
             "Oh my gosh, hi! You must be %s! Like, Jelo told me all about you. Okay, not all, he only said 'pogi' and 'tipid'. I'm Mika!",
             player->name);
    showDialogue("Mika", message);
    showDialogue(player->name, "Hi! Ma'am Mika, nice to meet you.");
    showDialogue("Mika", "Ew, no. Just Mika, please. Hindi pa ako matanda. And no 'Ma'am', okay? Ang awkward ng vibe.");
    showDialogue("Jelo", "Wala siyang binibigay na last name, bro. Mysterious. Parang may hidden past.");
    showDialogue("Mika", "Jelo, stop. Wait lang, tawagin ko si Sir Dante. Wag kayong maingay, strict 'yon.");

    ChangeBackground(&currentBg, IMG_BG_DANTE_OFFICE);

    showDialogue("Narrator",
                 "Dumating ang manager. Matangkad, seryoso, may naka-clip-on na ID. Tumingin siya sa resume mo ng limang segundo. Parang limang taon.");
    showDialogue("Sir Dante",
                 "Ikaw ba 'yung applicant? Dante. Sir Dante. May tanong ako, at gusto ko ng totoo.");

    const char *expOptions[] = {
        "\"Wala po, sir. Pero hindi po ako marunong magsinungaling.\"",
        "\"Meron po, sir. Dalawang taon na po ako sa ibang branch.\"",
        "\"Wala po, sir, pero mabilis po akong matuto.\""};
    int choice = showChoicePrompt("Sir Dante: May experience ka na ba sa fast-food?", expOptions, 3);

    if (choice == 1)
    {
        player->bossTrust += 2;
        showDialogue("Sir Dante", "Tapat ka. Bihira 'yan. Hindi ko kailangan ng perpekto, ang kailangan ko ay totoo. Tanggap ka.");
    }
    else if (choice == 2)
    {
        player->bossTrust -= 1;
        showDialogue("Sir Dante", "Dalawang taon. Hmm. Sige. Pero tandaan mo, nakikita ko lahat. Tanggap ka, pero nakamasid ako.");
    }
    else
    {
        player->bossTrust += 1;
        showDialogue("Sir Dante", "Mabilis matuto. Sige, patunayan mo bukas. Tanggap ka.");
    }

    player->isHired = 1;
    showDialogue(player->name, "Salamat po, sir! Hindi ko po kayo bibiguin.");
    showDialogue("Jelo", "Sheesh! Sabi ko sa'yo eh. Libre mo na ako mamaya, bro! HAHAHA!");
    showDialogue(player->name, "Wala pa nga akong sahod, Jelo. Wala pa nga akong uniform.");

    ChangeBackground(&currentBg, IMG_BG_COUNTER);

    showDialogue("Narrator",
                 "Dinala ka ni Mika sa prep area. Sa isang sulok, may maliit na mesa kung saan inilalagay ang mga order bago ibigay sa customer.");
    showDialogue("Mika",
                 "Okay, first lesson. Always check the receipt before giving the order. Kasi if mali, ikaw ang uulit, hindi ang customer.");
    showDialogue(player->name,
                 "So kailangan ko lang tingnan kung tama lahat ng items?");
    showDialogue("Mika",
                 "Exactly. Simple lang, but like, you'd be surprised kung ilang tao ang nagkakamali dito. Try mo!");
    showDialogue("Narrator",
                 "Naglagay si Mika ng tray sa harap mo.");

    orderCheckingGame(player);

    showDialogue("Mika",
                 "Not bad for a first-timer. Wait, may GCash ka ba? Kailangan ko ng numbers mo for the group chat ng crew.");

    const char *gcashOptions[] = {
        "\"Meron, pero 'yung laman, pamasahe lang.\"",
        "\"Hindi ko alam kung may laman. Pero sige, kunin mo.\"",
        "Ibigay lang ang number, walang biro."};
    choice = showChoicePrompt("Paano ka sasagot kay Mika?", gcashOptions, 3);

    if (choice == 1)
    {
        player->mikaBond += 1;
        updateHappiness(player, 3);
        showDialogue("Mika", "HAHAHA! Okay, that was actually funny. Wait, I like you na. Not in a weird way. In a coworker way. Probably.");
    }
    else if (choice == 2)
    {
        player->mikaBond += 1;
        showDialogue("Mika", "Ay, relatable. Okay, I'll text you na lang. Don't worry, libre lang ang pag-text.");
    }
    else
    {
        showDialogue("Mika", "Okay, noted! Professional. Very 'I have my life together'. Sure.");
    }

    ChangeBackground(&currentBg, IMG_BG_BEDROOM);
    showDialogue("Narrator",
                 "Tapos na ang unang araw ng training. Pauwi ka, may bagong trabaho, bagong kakilala, at bagong dahilan para mag-ipon.");
    showNoticeScreen("DAY 2 COMPLETE", "You got hired! Tomorrow: First Training Shift.", GOLD);
}

void orderCheckingGame(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_PREP_TABLE);
    PlaySfxSafe(gameAudio.sfxReceipt);
    PlaySfxSafe(gameAudio.sfxTray);

    const char *items[] = {"Burger", "Fries", "Drink"};
    int choice = showChoicePrompt(
        "RECEIPT: Burger 2, Fries 1, Drink 1 | TRAY: Burger 1, Fries 1, Drink 1\nWhich item has an incorrect quantity?",
        items, 3);

    if (choice == 1)
    {
        updateHappiness(player, 5);
        updateEnergy(player, -5);
        PlaySfxSafe(gameAudio.sfxCorrect);
        showNoticeScreen("ORDER CHECKING - CORRECT",
                         "Correct! Kulang ng isang burger sa tray.\nMika: Ayan! Sharp ka. Isang burger lang ang kulang, pero for a customer, that's the whole meal.\n(+5 Happiness, -5 Energy)",
                         GREEN);
    }
    else
    {
        updateHappiness(player, -5);
        updateEnergy(player, -10);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("ORDER CHECKING - INCORRECT",
                         "Incorrect! Ang kulang ay ang burger.\nMika: Okay lang, training pa naman. Pero sa totoong shift, reklamo agad 'yan.\n(-5 Happiness, -10 Energy)",
                         RED);
    }
}

// ============================================================================
// DAY 3: FIRST TRAINING SHIFT & CUSTOMER SERVICE MINI-GAME
// ============================================================================
void day3Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_STOCKROOM);
    showDialogue("Narrator",
                 "Hapon. Unang training shift mo. Binigyan ka ng uniform na size L. XS ka. Para kang batang nagsuot ng damit ni tatay.");
    showDialogue(player->name,
                 "Okay. Walang pressure. Sana lang hindi ako madapa habang may hawak na tray.");

    ChangeBackground(&currentBg, IMG_BG_COUNTER);
    showDialogue("Mika",
                 "Good aftie! Okay, today customers na. Real people, real reklamo. Ready ka na ba?");
    showDialogue(player->name, "Hindi. Pero sige.");
    showDialogue("Mika", "HAHAHA honest. I like that.");
    showDialogue("Sir Dante",
                 "Customer satisfaction. Ngumiti ka. Hindi ko sinasabing peke. Sinasabi kong ngumiti ka.");
    showDialogue(player->name, "Yes, sir.");
    showDialogue("Narrator",
                 "Pumunta ka sa counter. May lalaking naka-polo na paulit-ulit tumitingin sa relo niya. Mukhang hindi masaya.");

    customerServiceGame(player);

    PlayBgm(BGM_MIKA);
    showDialogue("Narrator",
                 "Pagkatapos ng huling customer, binigyan kayo ng 10-minute break. Umupo kayo ni Mika sa likod.");
    showDialogue("Mika",
                 "Okay, you survived your first customer. Wait, libre ko drinks. May promo kasi sa GCash. Ano sa'yo?");

    const char *drinkOptions[] = {
        "\"Sige, salamat! Libre eh, hindi ako tatanggi.\"",
        "\"Hindi, ako na. Nakakahiya, PHP 20 lang naman.\" (-PHP 20)",
        "\"Ikaw na lang. Tubig lang ako sa gripo.\""};
    int choice = showChoicePrompt("Paano ka sasagot kay Mika?", drinkOptions, 3);

    if (choice == 1)
    {
        player->mikaBond += 1;
        updateEnergy(player, 5);
        updateHappiness(player, 3);
        showDialogue("Mika", "See? Easy. Minsan okay lang tumanggap. Hindi ka naman nangungutang, diba?");
    }
    else if (choice == 2)
    {
        if (spendMoney(player, 20))
        {
            player->mikaBond += 2;
            updateEnergy(player, 5);
            updateHappiness(player, 3);
            showDialogue("Mika", "Wait, seriously? You paid for your own? Okay, that's actually... refreshing. Most people would've said yes agad.");
            showDialogue(player->name, "Kanal humor ko lang 'yon. Pride lang 'to. Hindi nakakain.");
        }
        else
        {
            player->mikaBond += 1;
            showDialogue("Mika", "Hala, wala kang pambayad no? Okay lang. Sige, libre na lang.");
        }
    }
    else
    {
        player->mikaBond += 1;
        updateHappiness(player, 2);
        showDialogue("Mika", "Gripo? HAHAHA stop. Okay, I'll buy you iced tea. Wag ka nang kumontra, ang kulit mo.");
    }

    SetSceneLayers(false, true);
    PlaySfxSafe(gameAudio.sfxPhoneVibrate);
    showDialogue("Narrator",
                 "Nag-vibrate ang phone ni Mika sa mesa. Nakita mo ang screen: 'Papa - 12 missed calls'. Mabilis niya itong tinalikuran.");
    showDialogue(player->name, "Ay, may tumatawag sa'yo. Labindalawa.");
    showDialogue("Mika", "Ah. Wala 'yan. Spam. Very persistent spam.");
    SetSceneLayers(false, false);
    showDialogue("Narrator", "Hindi mo siya pinilit magsabi. Pero hindi mo rin nakalimutan.");

    ChangeBackground(&currentBg, IMG_BG_BEDROOM);
    showDialogue("Narrator",
                 "Natapos ang shift. Pauwi ka, pagod, pero may konting ngiti. Ngayon ka lang nakipag-usap sa isang tao na parang hindi mo kailangang umarte.");
    showNoticeScreen("DAY 3 COMPLETE", "First training shift finished!", GOLD);
}

void customerServiceGame(struct Player *player)
{
    const char *responses[] = {
        "\"Sir, wait lang po, marami pa pong nauna sa inyo.\"",
        "\"Pasensya na po, sir. Titingnan ko po agad sa kusina.\"",
        "\"Sir, hindi po 'twenty minutes'. Sampu lang po.\""};

    int choice = showChoicePrompt(
        "Customer: \"Excuse me! Twenty minutes na 'yung order ko!\"\nHow will you respond?",
        responses, 3);

    updateEnergy(player, -5);

    if (choice == 2)
    {
        updateHappiness(player, 5);
        player->bossTrust += 1;
        showNoticeScreen("CUSTOMER SERVICE - GREAT RESPONSE",
                         "Nag-sorry ka at kumilos ka agad.\nMika: Ayan! 'Yan ang customer service.\n(+5 Happiness, +1 Boss Trust, -5 Energy)",
                         GREEN);
    }
    else if (choice == 1)
    {
        updateHappiness(player, -2);
        showNoticeScreen("CUSTOMER SERVICE - COULD BE BETTER",
                         "Hindi siya nagalit, pero hindi rin siya natuwa.\nMika: Next time, mag-sorry ka muna.\n(-2 Happiness, -5 Energy)",
                         ORANGE);
    }
    else
    {
        updateHappiness(player, -5);
        player->bossTrust -= 1;
        showNoticeScreen("CUSTOMER SERVICE - POOR RESPONSE",
                         "Mas lalo siyang nagalit.\nSir Dante: Hindi tayo nanalo sa argument.\n(-5 Happiness, -1 Boss Trust, -5 Energy)",
                         RED);
    }
}

// ============================================================================
// CASHIER CHALLENGES (EASY, MEDIUM, HARD)
// ============================================================================
void cashierChallenge(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_REGISTER);
    PlaySfxSafe(gameAudio.sfxRegisterOpen);
    PlaySfxSafe(gameAudio.sfxReceipt);
    const char *changes[] = {"PHP 30", "PHP 10", "PHP 20"};
    int choice = showChoicePrompt(
        "ORDER: Burger PHP 50 + Fries PHP 30 = Total PHP 80 | Payment: PHP 100\nHow much change should you give?",
        changes, 3);

    updateEnergy(player, -3);

    if (choice == 3)
    {
        updateHappiness(player, 5);
        PlaySfxSafe(gameAudio.sfxCorrect);
        showNoticeScreen("CASHIER CHALLENGE - CORRECT",
                         "Correct! 100 - 80 = PHP 20.\nMika: Smooth! Walang kaba, walang kulang.\n(+5 Happiness, -3 Energy)",
                         GREEN);
    }
    else
    {
        loseMoney(player, 30);
        player->drawerShort += 30;
        updateHappiness(player, -5);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("CASHIER CHALLENGE - ERROR",
                         "Incorrect! Correct change was PHP 20.\nError fee deducted: -PHP 30 (-5 Happiness, -3 Energy)",
                         RED);
    }
}

void cashierChallengeMedium(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_REGISTER);
    PlaySfxSafe(gameAudio.sfxRegisterOpen);
    PlaySfxSafe(gameAudio.sfxReceipt);
    const char *changes[] = {"PHP 30", "PHP 40", "PHP 20"};
    int choice = showChoicePrompt(
        "ORDER: 2x Burger (100) + 1x Fries (30) + 2x Drinks (40) = Total PHP 170 | Payment: PHP 200\nHow much change should you give?",
        changes, 3);

    updateEnergy(player, -5);

    if (choice == 1)
    {
        updateHappiness(player, 8);
        PlaySfxSafe(gameAudio.sfxCorrect);
        showNoticeScreen("CASHIER CHALLENGE (MEDIUM) - CORRECT",
                         "Correct! 200 - 170 = PHP 30.\nMika: Clean! Kahit mahaba ang order, hindi ka nalito.\n(+8 Happiness, -5 Energy)",
                         GREEN);
    }
    else
    {
        loseMoney(player, 40);
        player->drawerShort += 40;
        updateHappiness(player, -8);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("CASHIER CHALLENGE (MEDIUM) - ERROR",
                         "Incorrect! Total was PHP 170, change was PHP 30.\nError fee deducted: -PHP 40 (-8 Happiness, -5 Energy)",
                         RED);
    }
}

void cashierChallengeHard(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_REGISTER);
    PlaySfxSafe(gameAudio.sfxRegisterOpen);
    PlaySfxSafe(gameAudio.sfxReceipt);
    const char *c1Options[] = {"PHP 20", "PHP 30", "PHP 10"};
    const char *c2Options[] = {"PHP 90", "PHP 80", "PHP 100"};

    int choice1 = showChoicePrompt(
        "RUSH HOUR - CUSTOMER 1: 3x Burger (150) + 2x Drinks (40) = PHP 190 | Paid: PHP 200\nChange for Customer 1?",
        c1Options, 3);

    int choice2 = showChoicePrompt(
        "RUSH HOUR - CUSTOMER 2: 2x Fries (60) + 1x Burger (50) = PHP 110 | Paid: PHP 200\nChange for Customer 2?",
        c2Options, 3);

    updateEnergy(player, -8);

    if (choice1 == 3 && choice2 == 1)
    {
        player->bossTrust += 1;
        updateHappiness(player, 10);
        PlaySfxSafe(gameAudio.sfxPerfect);
        showNoticeScreen("CASHIER CHALLENGE (HARD) - PERFECT",
                         "Excellent! Customer 1 change: PHP 10. Customer 2 change: PHP 90.\nSir Dante: Walang kulang. Ayos.\n(+10 Happiness, +1 Boss Trust, -8 Energy)",
                         GREEN);
    }
    else if (choice1 == 3 || choice2 == 1)
    {
        loseMoney(player, 30);
        player->drawerShort += 30;
        updateHappiness(player, -2);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("CASHIER CHALLENGE (HARD) - PARTIAL",
                         "One transaction was correct, one was wrong. (Expected: PHP 10 and PHP 90)\nError fee deducted: -PHP 30 (-2 Happiness, -8 Energy)",
                         ORANGE);
    }
    else
    {
        loseMoney(player, 60);
        player->drawerShort += 60;
        updateHappiness(player, -10);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("CASHIER CHALLENGE (HARD) - BOTH WRONG",
                         "Both transactions were wrong. (Expected: PHP 10 and PHP 90)\nError fee deducted: -PHP 60 (-10 Happiness, -8 Energy)",
                         RED);
    }
}

// ============================================================================
// SCAM DETECTIVE MINI-GAMES
// ============================================================================
void scamDetectiveEasy(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_SCAM_PHONE);
    PlaySfxSafe(gameAudio.sfxScamAlert);
    const char *opts[] = {
        "Reply with your bank password to 'verify' your account.",
        "Send PHP 300 immediately before the prize expires.",
        "Ignore, block, and report the number."};

    int choice = showChoicePrompt(
        "TEXT: \"CONGRATULATIONS! Claim PHP 50,000 prize. Pay PHP 300 fee.\"\nWhat should you do?",
        opts, 3);

    updateEnergy(player, -3);

    if (choice == 3)
    {
        updateHappiness(player, 5);
        PlaySfxSafe(gameAudio.sfxCorrect);
        showNoticeScreen("SCAM DETECTIVE (EASY) - SAFE",
                         "Correct! Never pay fees or share passwords for unexpected prizes.\n(+5 Happiness, -3 Energy)",
                         GREEN);
    }
    else if (choice == 2)
    {
        loseMoney(player, 300);
        updateHappiness(player, -8);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("SCAM DETECTIVE (EASY) - SCAMMED",
                         "You got scammed! Lost PHP 300. (-8 Happiness, -3 Energy)",
                         RED);
    }
    else
    {
        loseMoney(player, 300);
        updateHappiness(player, -10);
        showNoticeScreen("SCAM DETECTIVE (EASY) - SCAMMED",
                         "You got scammed! Lost PHP 300. (-10 Happiness, -3 Energy)",
                         RED);
    }
}

void scamDetectiveMedium(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_SCAM_PHONE);
    PlaySfxSafe(gameAudio.sfxScamAlert);
    const char *opts[] = {
        "The message was sent through text.",
        "It promises guaranteed profit from betting.",
        "The message calls you 'Pre'."};

    int choice = showChoicePrompt(
        "MSG: \"Pre! Deposit PHP 500 for guaranteed PHP 1,000 return tomorrow!\"\nBiggest warning sign?",
        opts, 3);

    updateEnergy(player, -5);

    if (choice == 2)
    {
        updateHappiness(player, 8);
        PlaySfxSafe(gameAudio.sfxCorrect);
        showNoticeScreen("SCAM DETECTIVE (MEDIUM) - SAFE",
                         "Correct! Betting involves risk; guaranteed profit is a major red flag.\n(+8 Happiness, -5 Energy)",
                         GREEN);
    }
    else
    {
        loseMoney(player, 500);
        updateHappiness(player, -8);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("SCAM DETECTIVE (MEDIUM) - SCAMMED",
                         "You sent the deposit and lost PHP 500. (-8 Happiness, -5 Energy)",
                         RED);
    }
}

void scamDetectiveHard(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_SCAM_PHONE);
    PlaySfxSafe(gameAudio.sfxScamAlert);
    const char *q1Opts[] = {
        "The message contains numbers.",
        "Guaranteed returns and pressure to deposit fast.",
        "The person uses an online account."};
    const char *q2Opts[] = {
        "The offer has a company name.",
        "The message has a greeting.",
        "You must invite friends before you can withdraw."};

    int c1 = showChoicePrompt(
        "OFFER: \"Earn PHP 5,000 daily! Deposit PHP 1,000, no risk, invite 3 friends!\"\nQ1: Which is a warning sign?",
        q1Opts, 3);
    int c2 = showChoicePrompt(
        "Q2: What is another serious warning sign?",
        q2Opts, 3);

    updateEnergy(player, -8);

    if (c1 == 2 && c2 == 3)
    {
        player->friendship += 1;
        updateHappiness(player, 10);
        PlaySfxSafe(gameAudio.sfxPerfect);
        showNoticeScreen("SCAM DETECTIVE (HARD) - EXCELLENT",
                         "You spotted both pyramid/scam warning signs and saved screenshots!\n(+10 Happiness, +1 Jelo Friendship, -8 Energy)",
                         GREEN);
    }
    else if (c1 == 2 || c2 == 3)
    {
        loseMoney(player, 300);
        updateHappiness(player, -2);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("SCAM DETECTIVE (HARD) - PARTIAL",
                         "You spotted one warning sign but lost PHP 300 before stopping.\n(-2 Happiness, -8 Energy)",
                         ORANGE);
    }
    else
    {
        loseMoney(player, 800);
        updateHappiness(player, -10);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("SCAM DETECTIVE (HARD) - SCAMMED",
                         "You missed both warning signs and lost PHP 800!\n(-10 Happiness, -8 Energy)",
                         RED);
    }
}

// ============================================================================
// BUDGET SHOPPING MINI-GAMES
// ============================================================================
void budgetShoppingEasy(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_GROCERY);
    const char *opts[] = {
        "Rice + Soft drink",
        "Eggs + Bread + Soft drink",
        "Rice + Eggs + Bread"};

    int choice = showChoicePrompt(
        "Items: Rice (50), Eggs (40), Bread (30), Soft drink (40)\nWhich combination costs exactly PHP 120?",
        opts, 3);

    updateEnergy(player, -3);

    if (choice == 3)
    {
        updateHappiness(player, 5);
        PlaySfxSafe(gameAudio.sfxCorrect);
        showNoticeScreen("BUDGET SHOPPING (EASY) - CORRECT",
                         "50 + 40 + 30 = PHP 120! (+5 Happiness, -3 Energy)",
                         GREEN);
    }
    else
    {
        loseMoney(player, 30);
        updateHappiness(player, -5);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("BUDGET SHOPPING (EASY) - MISTAKE",
                         "Rice + Eggs + Bread = PHP 120. Top-up loss: -PHP 30 (-5 Happiness, -3 Energy)",
                         RED);
    }
}

void budgetShoppingMedium(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_GROCERY);
    const char *opts[] = {
        "Rice + Eggs + Soft drink + Sardines (PHP 175)",
        "Rice + Eggs + Vegetables + Sardines (PHP 180)",
        "Rice + Vegetables + Soft drink (PHP 135)"};

    int choice = showChoicePrompt(
        "Budget: PHP 200. Need rice, protein, and vegetables.\nWhich combination fits best?",
        opts, 3);

    updateEnergy(player, -5);

    if (choice == 2)
    {
        updateHappiness(player, 8);
        PlaySfxSafe(gameAudio.sfxCorrect);
        showNoticeScreen("BUDGET SHOPPING (MEDIUM) - GREAT",
                         "PHP 180 covers rice, protein, and vegetables within budget! (+8 Happiness, -5 Energy)",
                         GREEN);
    }
    else
    {
        loseMoney(player, 30);
        updateHappiness(player, -3);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("BUDGET SHOPPING (MEDIUM) - MISSED NUTRIENT",
                         "You missed a food group and spent an extra PHP 30. (-3 Happiness, -5 Energy)",
                         ORANGE);
    }
}

void budgetShoppingHard(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_GROCERY);
    const char *opts[] = {
        "Food + Transportation + Milk tea + Snacks (PHP 250)",
        "Food + Printing + Milk tea + Water (PHP 225)",
        "Food + Transportation + Printing + Water (PHP 165)"};

    int choice = showChoicePrompt(
        "Budget: PHP 250. Priorities: Food (80), Transpo (30), Printing (40), Water (15).\nWhich covers all 4 necessities?",
        opts, 3);

    updateEnergy(player, -5);

    if (choice == 3)
    {
        updateHappiness(player, 10);
        PlaySfxSafe(gameAudio.sfxPerfect);
        showNoticeScreen("BUDGET SHOPPING (HARD) - EXCELLENT",
                         "80 + 30 + 40 + 15 = PHP 165! All necessities covered with PHP 85 left.\n(+10 Happiness, -5 Energy)",
                         GREEN);
    }
    else
    {
        loseMoney(player, 50);
        updateHappiness(player, -8);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("BUDGET SHOPPING (HARD) - BUDGET SLIP",
                         "Missing a necessity caused an emergency expense of PHP 50.\n(-8 Happiness, -5 Energy)",
                         RED);
    }
}

// ============================================================================
// FINANCIAL QUIZ MINI-GAMES
// ============================================================================
void financialQuizEasy(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_QUIZ_DESK);
    const char *opts[] = {
        "Buy the accessory first. Sayang ang sale!",
        "Buy the accessory and earn extra money later.",
        "Set aside money for necessities before considering the accessory."};

    int choice = showChoicePrompt(
        "Weekly PHP 1,000: Transpo (250) + Meals (400) + School (200) = PHP 850.\nMost responsible decision?",
        opts, 3);

    updateEnergy(player, -3);

    if (choice == 3)
    {
        updateHappiness(player, 8);
        PlaySfxSafe(gameAudio.sfxCorrect);
        showNoticeScreen("FINANCIAL QUIZ (EASY) - CORRECT",
                         "Necessities first, wants last! (+8 Happiness, -3 Energy)",
                         GREEN);
    }
    else
    {
        loseMoney(player, 100);
        updateHappiness(player, -4);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("FINANCIAL QUIZ (EASY) - IMPULSE BUY",
                         "Prioritizing wants over necessities cost you PHP 100. (-4 Happiness, -3 Energy)",
                         RED);
    }
}

void financialQuizMedium(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_QUIZ_DESK);
    const char *opts[] = {
        "Reserve the project money and borrow a phone until payday.",
        "Repair your phone immediately and find a way to pay for the project.",
        "Pay for the repair and ask for an extension on the project."};

    int choice = showChoicePrompt(
        "Savings: PHP 1,200. Project due in 3 days (PHP 700). Phone repair (PHP 800).\nMost responsible decision?",
        opts, 3);

    updateEnergy(player, -3);

    if (choice == 1)
    {
        updateHappiness(player, 8);
        PlaySfxSafe(gameAudio.sfxCorrect);
        showNoticeScreen("FINANCIAL QUIZ (MEDIUM) - CORRECT",
                         "Project has a strict deadline; borrowing a phone until payday protects your funds.\n(+8 Happiness, -3 Energy)",
                         GREEN);
    }
    else
    {
        loseMoney(player, 150);
        updateHappiness(player, -6);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("FINANCIAL QUIZ (MEDIUM) - RUSH/LATE FEES",
                         "Cash crunch caused rush/late fees of PHP 150. (-6 Happiness, -3 Energy)",
                         RED);
    }
}

void financialQuizHard(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_QUIZ_DESK);
    const char *opts[] = {
        "Invest PHP 1,000 for high weekly returns.",
        "Verify the company and its risks first. Invest only what you can afford to lose.",
        "Borrow PHP 1,000 to invest without touching savings."};

    int choice = showChoicePrompt(
        "Savings: PHP 3,000. Need PHP 1,000 school + PHP 1,000 emergency.\nFriend offers 20% weekly unverified return:",
        opts, 3);

    updateEnergy(player, -5);

    if (choice == 2)
    {
        updateHappiness(player, 10);
        PlaySfxSafe(gameAudio.sfxPerfect);
        showNoticeScreen("FINANCIAL QUIZ (HARD) - EXCELLENT",
                         "Always verify before investing and never risk money you need!\n(+10 Happiness, -5 Energy)",
                         GREEN);
    }
    else
    {
        loseMoney(player, 400);
        updateHappiness(player, -10);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("FINANCIAL QUIZ (HARD) - UNVERIFIED INVESTMENT",
                         "The unverified scheme vanished and you lost PHP 400.\n(-10 Happiness, -5 Energy)",
                         RED);
    }
}

// ============================================================================
// DAY 4: HANDLING ORDERS & JELO VISIT
// ============================================================================
void day4Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_COUNTER);
    PlaySfxSafe(gameAudio.sfxDoorBell);
    showDialogue("Narrator",
                 "Tanghali na. Pagdating mo sa branch, parang may concert. Puno ang pila hanggang labas ng pinto.");
    showDialogue("Mika",
                 "Good timing! Lunch rush na. Welcome to the real world, bestie.");
    showDialogue(player->name,
                 "Bestie? Isang araw pa lang tayo magkakilala.");
    showDialogue("Mika",
                 "Day 3 na. It counts. Basta focus, one order at a time. Don't panic. Panic is expensive.");
    showDialogue("Sir Dante",
                 "Lahat tayo kailangan ngayon. Walang magkakamali. Hindi ako nagbibiro.");
    showDialogue("Narrator",
                 "Pumuwesto ka sa counter. Sunod-sunod ang order. Parang sinasabuyan ka ng resibo.");

    multipleOrderGame(player);

    showDialogue("Narrator",
                 "Pagkatapos ng rush, bumukas ang pinto. Si Jelo. Naka-sunglasses, kahit hapon na.");
    showDialogue("Jelo",
                 "Bro! Sheesh, ang bango dito. Gutom na gutom na ako. Pa-fries naman, libre na lang. Free sample, ganon.");
    showDialogue("Narrator",
                 "Nakatingin sa'yo ang kaibigan mo. Sa kabilang dulo, nakatingin din si Sir Dante.");

    const char *jeloOpts[] = {
        "Palihim na bigyan si Jelo ng libreng fries.",
        "\"Pare, hindi pwede. Trabaho 'to.\" (walang libre)",
        "Bayaran ang fries ni Jelo gamit ang pera mo. (-PHP 30)"};
    int choice = showChoicePrompt("Jelo asks for free fries while Sir Dante watches. What will you do?", jeloOpts, 3);

    if (choice == 1)
    {
        player->friendship += 1;
        player->bossTrust -= 1;
        updateHappiness(player, 3);
        showDialogue("Sir Dante", "Nakita ko 'yon. Hindi ako nagsalita ngayon. Pero nakita ko.");
    }
    else if (choice == 2)
    {
        player->bossTrust += 1;
        updateHappiness(player, -2);
        showDialogue("Jelo", "Grabe, bro. Pero sige, respeto. Trabaho 'yan. Susubukan ko na lang mag-ayuno. Charot.");
    }
    else
    {
        if (spendMoney(player, 30))
        {
            player->friendship += 1;
            player->bossTrust += 1;
            updateHappiness(player, 3);
            showDialogue("Jelo", "Bro... seryoso? Babawi ako, promise. Hindi ko 'to makakalimutan.");
            showDialogue("Sir Dante", "Binayaran mo. Tama. Hindi mo ginamit ang pwesto mo.");
        }
        else
        {
            player->bossTrust += 1;
            showDialogue("Jelo", "Wala kang pera? Same, bro. Same.");
        }
    }

    showDialogue("Mika", "Wow, drama. Anyway, you survived the rush. Proud of you, ha.");
    ChangeBackground(&currentBg, IMG_BG_BEDROOM);
    showDialogue("Narrator", "Natapos ang shift. Pagod ka, pero may nabuong tiwala. Kay Sir Dante, kay Mika, at kay Jelo.");
    showNoticeScreen("DAY 4 COMPLETE", "Lunch rush survived!", GOLD);
}

void multipleOrderGame(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_PREP_TABLE);
    PlaySfxSafe(gameAudio.sfxReceipt);
    PlaySfxSafe(gameAudio.sfxTray);
    const char *items[] = {"Burger", "Fries", "Drinks"};
    int choice = showChoicePrompt(
        "RECEIPT: Burger 2, Fries 2, Drinks 3 | PREPARED: Burger 2, Fries 1, Drinks 3\nWhich item is missing?",
        items, 3);

    if (choice == 2)
    {
        updateHappiness(player, 5);
        updateEnergy(player, -8);
        PlaySfxSafe(gameAudio.sfxCorrect);
        showNoticeScreen("MULTIPLE ORDER CHALLENGE - CORRECT",
                         "Correct! Kulang ng isang fries.\nMika: Nice catch! (+5 Happiness, -8 Energy)",
                         GREEN);
    }
    else
    {
        updateHappiness(player, -5);
        updateEnergy(player, -12);
        PlaySfxSafe(gameAudio.sfxWrong);
        showNoticeScreen("MULTIPLE ORDER CHALLENGE - INCORRECT",
                         "Incorrect! Ang kulang ay ang fries.\n(-5 Happiness, -12 Energy)",
                         RED);
    }
}

// ============================================================================
// DAY 5: SALARY DISCUSSION
// ============================================================================
void day5Story(struct Player *player)
{
    char message[256];
    ChangeBackground(&currentBg, IMG_BG_BRANCH_FRONT);

    showDialogue("Narrator",
                 "Hapon. May nakapaskil na schedule sa bulletin board. Nandoon ang pangalan mo. Mali lang ang spelling, pero okay na 'yon. Opisyal na.");

    ChangeBackground(&currentBg, IMG_BG_DANTE_OFFICE);
    showDialogue("Sir Dante", "Ikaw. Sa opisina ko. Isara mo ang pinto.");
    showDialogue(player->name, "Sir, may kasalanan po ba ako?");
    showDialogue("Sir Dante", "Wala. Kaya nga nakakapagtaka. Umupo ka.");

    snprintf(message, sizeof(message),
             "Tapos na ang training mo. Simula ngayon, PHP %d kada 8-hour shift. Cash, same day. Walang paligoy-ligoy.",
             SHIFT_PAY);
    showDialogue("Sir Dante", message);

    snprintf(message, sizeof(message),
             "May isang patakaran. Kapag mas mababa sa %d ang energy mo, uuwi ka. Hindi ako nagpapa-duty ng zombie. Magkakamali ka lang, tapos ako ang haharap sa customer.",
             MIN_SHIFT_ENERGY);
    showDialogue("Sir Dante", message);

    const char *replyOpts[] = {
        "\"Salamat po, sir. Malaking tulong po ito sa tuition ko.\"",
        "\"Sir, may chance po bang tumaas 'yan balang araw?\"",
        "\"Sir, PHP 610 lang? Ang liit naman po.\""};
    int choice = showChoicePrompt("Paano ka sasagot kay Sir Dante?", replyOpts, 3);

    if (choice == 1)
    {
        player->bossTrust += 2;
        updateHappiness(player, 5);
        showDialogue("Sir Dante", "Hindi ko hinihingi ang pasasalamat. Pero tinatanggap ko. Ituloy mo 'yan.");
    }
    else if (choice == 2)
    {
        player->bossTrust += 1;
        showDialogue("Sir Dante", "Magandang tanong. Hindi ako nagbibigay ng pangako. Patunayan mo muna, tapos pag-usapan natin.");
    }
    else
    {
        player->bossTrust -= 2;
        updateHappiness(player, -5);
        showDialogue("Sir Dante", "Ang liit? Sige. Maraming nakapila sa labas na papayag sa ganyang liit. Lumabas ka, pag-isipan mo kung bakit ka nandito.");
        showDialogue(player->name, "Sir... sorry po. Hindi ko po sinasadya. Nag-joke lang po ako. Hindi po pala bagay.");
    }

    ChangeBackground(&currentBg, IMG_BG_COUNTER);
    showDialogue("Narrator",
                 "Paglabas mo ng opisina, nakasandal si Mika sa pader, nagkukunwaring nag-aayos ng sachet ng ketchup.");

    if (choice == 3)
    {
        showDialogue("Mika", "Oh my gosh. Bakit mo sinabi 'yon? Don't worry, ganyan lang talaga si Sir Dante kapag may tinamaan. Pero next time, bawas-bawas sa kanal, ha?");
    }
    else
    {
        player->mikaBond += 1;
        showDialogue("Mika", "Narinig ko 'yung sagot mo. Hindi ka nag-demand, hindi ka nag-flex. Honestly? Refreshing. Congrats, bestie!");
    }

    showDialogue(player->name,
                 "Salamat. Wala pa nga akong sahod, pero feeling ko mayaman na ako. Kahit PHP 250 lang laman ng wallet.");

    player->trainingCompleted = 1;
    showNoticeScreen("DAY 5 COMPLETE", "Training completed! You are now qualified for regular shifts (PHP 610/shift).", GOLD);
}

// ============================================================================
// DAY 6 & WEEKEND CHOICES
// ============================================================================
void day6Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_BEDROOM);
    showDialogue("Narrator",
                 "Sabado. Walang class. Gising ka na ng 6 AM pa rin, kasi ang katawan mo ay hindi marunong mag-weekend.");
    showDialogue(player->name,
                 "Wala akong pasok. Pero ang bulsa ko, may pasok pa rin.");
    SetSceneLayers(false, true);
    PlaySfxSafe(gameAudio.sfxPhoneNotif);
    showDialogue("Narrator",
                 "Nag-vibrate ang phone mo. Group chat. Pangalan ng group: 'BLOCK 3 PROGRAMMERS'. Si Jelo ang unang nag-message.");
    showDialogue("Jelo",
                 "Bro! Gimik tayo today! Ngl, lowkey stressed ako sa buhay. May bago akong spot, super aesthetic. Puro vibes.");
    showDialogue(player->name, "Aesthetic ba o mahal?");
    showDialogue("Jelo", "...Both. Pero libre naman tumingin, diba? Window shopping lang!");
    showDialogue("Narrator", "Makalipas ang ilang minuto, may bagong message. Galing kay Mika.");
    showDialogue("Mika",
                 "Hiii! So, like, we're short-staffed today. Sir Dante didn't say it, pero halata naman. Gusto mo ng extra shift? PHP 610 'yan, ha.");
    SetSceneLayers(false, false);
    showDialogue(player->name,
                 "Para sa PHP 610, hindi lang ako papasok, tatakbo pa ako papunta.");
    showDialogue("Narrator",
                 "Nasa harap mo ang dalawang gusto: kumita o magpahinga. Pero sa huli, ikaw lang ang makakapili.");

    weekendChoice(player);

    ChangeBackground(&currentBg, IMG_BG_BEDROOM);
    showDialogue("Narrator",
                 "Natapos ang Sabado. Habang nakahiga ka, napansin mong ang tagal mo nang hindi nakahinga nang ganito.");
    showNoticeScreen("DAY 6 COMPLETE", "Saturday activities wrapped up!", GOLD);
}

void weekendChoice(struct Player *player)
{
    if (currentBg.id == 0)
    {
        ChangeBackground(&currentBg, IMG_BG_BEDROOM);
    }
    const char *baseOpts[4];
    baseOpts[0] = "Take an extra 8-hour shift (+PHP 610, -25 Energy, +5 Happiness)";
    baseOpts[1] = "Rest at home (+15 Energy, +5 Happiness)";
    baseOpts[2] = "Hang out with Jelo (-PHP 80 if available, +Happiness)";
    baseOpts[3] = "Hang out with Mika (-PHP 100, +1 Mika Bond, +15 Happiness)";

    int count = (player->mikaBond >= 4) ? 4 : 3;
    char prompt[220];
    bool done = false;

    while (!done)
    {
        snprintf(prompt, sizeof(prompt),
                 "WEEKEND ACTIVITIES | Money: PHP %d | Energy: %d/100 | Happiness: %d/100%s",
                 player->money, player->energy, player->happiness,
                 (player->energy < MIN_SHIFT_ENERGY) ? "\n(Low energy: may not qualify for a shift)" : "");

        int choice = showChoicePrompt(prompt, baseOpts, count);

        if (choice == 1)
        {
            ChangeBackground(&currentBg, IMG_BG_BRANCH);
            if (completeWorkShift(player))
            {
                updateHappiness(player, 5);
                showNoticeScreen("WEEKEND SHIFT", "Pagod ka, pero may laman na ulit ang bulsa mo. (+5 Happiness)", GREEN);
                done = true;
            }
        }
        else if (choice == 2)
        {
            ChangeBackground(&currentBg, IMG_BG_BEDROOM);
            updateEnergy(player, 15);
            updateHappiness(player, 5);
            showNoticeScreen("REST DAY", "Natulog ka, nag-scroll, natulog ulit. Perfect na Sabado. (+15 Energy, +5 Happiness)", SKYBLUE);
            done = true;
        }
        else if (choice == 3)
        {
            ChangeBackground(&currentBg, IMG_BG_HANGOUT_JELO);
            if (spendMoney(player, 80))
            {
                updateEnergy(player, 5);
                updateHappiness(player, 15);
                showNoticeScreen("HANG OUT WITH JELO", "Nag-gala kayo ni Jelo. Siya ang nag-flex, ikaw ang nagbayad ng fishball. (-PHP 80, +5 Energy, +15 Happiness)", GREEN);
            }
            else
            {
                updateHappiness(player, 8);
                showNoticeScreen("HANG OUT WITH JELO", "Wala kayong pera pareho, kaya tumambay na lang kayo sa kanto at nagkwentuhan. (+8 Happiness)", SKYBLUE);
            }
            done = true;
        }
        else if (choice == 4)
        {
            ChangeBackground(&currentBg, IMG_BG_HANGOUT_MIKA);
            if (spendMoney(player, 100))
            {
                player->mikaBond += 1;
                updateEnergy(player, -5);
                updateHappiness(player, 15);
                showNoticeScreen("HANG OUT WITH MIKA", "Simpleng turo-turo trip with Mika! (-PHP 100, +1 Mika Bond, +15 Happiness)", PINK);
                done = true;
            }
            else
            {
                showNoticeScreen("INSUFFICIENT FUNDS", "Hindi sapat ang pera mo. Pumili ng iba.", RED);
            }
        }
    }
}

void weekendWorkChoice(struct Player *player)
{
    const char *opts[] = {
        "Work an 8-hour shift (+PHP 610, -25 Energy)",
        "Rest and recover energy (+20 Energy)"};
    int choice = showChoicePrompt("WEEKEND ACTIVITY: Work or Rest?", opts, 2);

    if (choice == 1)
    {
        completeWorkShift(player);
    }
    else
    {
        updateEnergy(player, 20);
        showNoticeScreen("REST", "You decided to rest today. (+20 Energy)", SKYBLUE);
    }
}

// ============================================================================
// DAY 7 & WEEKLY REPORT
// ============================================================================
void day7Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_BEDROOM);
    showDialogue("Narrator",
                 "Linggo. Isang linggo ka nang estudyante at empleyado. Hindi mo alam kung nag-level up ka o nag-bayad lang ng utang sa tulog.");
    showDialogue("Jelo",
                 "Bro! Kumusta first week? Buhay ka pa ba? HAHAHA. Ako, buhay pero tuyo ang wallet.");
    showDialogue(player->name,
                 "Buhay pa. Pero parang ang katawan ko ay naka-airplane mode.");
    SetSceneLayers(false, true);
    PlayBgm(BGM_SAD);
    PlaySfxSafe(gameAudio.sfxPhoneRing);
    showDialogue("Narrator",
                 "Nag-ring ang phone mo. 'Nanay'. Sinagot mo agad.");
    showDialogue("Nanay",
                 "Anak, kumain ka na ba? Maraming benta kanina, ubos ang pandesal. Mag-ingat ka diyan, ha.");
    showDialogue(player->name,
                 "Opo, ma. Kumain na po ako.");
    showDialogue("Narrator",
                 "Hindi mo sinabi na ang almusal mo ay tubig at pag-asa. Alam mong ang allowance mo ay galing sa tinda ni nanay.");

    const char *momOpts[] = {
        "Magpadala ng PHP 100 kay nanay via GCash.",
        "Mag-reply lang ng \"Opo ma, ingat ka rin.\""};
    int choice = showChoicePrompt("Ano ang gagawin mo?", momOpts, 2);

    if (choice == 1)
    {
        if (spendMoney(player, 100))
        {
            updateHappiness(player, 10);
            showDialogue("Nanay", "Anak, hindi mo kailangang magpadala. Pero salamat. Tapusin mo lang ang pag-aaral mo, 'yan ang bayad.");
        }
        else
        {
            updateHappiness(player, -2);
            showDialogue("Narrator", "Binuksan mo ang GCash. Hindi sapat ang laman. Isinara mo na lang. Babawi ka.");
        }
    }
    else
    {
        updateHappiness(player, 2);
        showDialogue("Nanay", "Sige, anak. Ingat ka palagi.");
    }
    SetSceneLayers(false, false);

    showDialogue("Narrator", "Linggo ng hapon. Wala kang pasok, pero may kailangan kang pagpasyahan.");
    showDialogue(player->name, "Pahinga o pera? Ang hirap pumili kapag pareho kong kailangan.");
}

void weeklyReport(struct Player *player, int daysCompleted)
{
    int daysLeft = 30 - daysCompleted;
    int remaining = SAVINGS_TARGET - player->money;
    char report[768];
    char line[256];

    snprintf(report, sizeof(report),
             "Days Completed: %d / 30\nMoney: PHP %d | Earnings: PHP %d | Expenses: PHP %d\nSavings Target: PHP %d\n",
             daysCompleted, player->money, player->totalEarnings, player->totalExpenses, SAVINGS_TARGET);

    if (remaining > 0 && daysLeft > 0)
    {
        snprintf(line, sizeof(line),
                 "Remaining to Goal: PHP %d (~PHP %d/day over %d days left)\n",
                 remaining, remaining / daysLeft, daysLeft);
        strcat(report, line);
    }
    else if (remaining <= 0)
    {
        strcat(report, "Savings Goal: ACHIEVED!\n");
    }

    if (player->energy < 40)
        strcat(report, "Warning: You are very tired. Rest before your next shift.\n");
    if (player->happiness < 40)
        strcat(report, "Warning: You are burning out. Do something fun soon.\n");

    char title[64];
    snprintf(title, sizeof(title), "WEEKLY REPORT - END OF WEEK %d", daysCompleted / 7);
    showNoticeScreen(title, report, GOLD);
}

// ============================================================================
// WORK SHIFT HELPER & DAY 8: CASHIER DEBUT
// ============================================================================
int completeWorkShift(struct Player *player)
{
    if (player->isHired != 1 || player->trainingCompleted != 1)
    {
        showNoticeScreen("NOT QUALIFIED", "You are not yet qualified for a regular shift!", RED);
        return 0;
    }

    if (player->workedToday == 1)
    {
        showNoticeScreen("SHIFT LIMIT", "You have already completed a shift today!", ORANGE);
        return 0;
    }

    if (player->energy < MIN_SHIFT_ENERGY)
    {
        showNoticeScreen("TOO EXHAUSTED",
                         "Sir Dante: \"Umuwi ka muna. Hindi kita papayagang mag-duty nang ganyan.\"\nNo pay today.",
                         RED);
        return 0;
    }

    updateMoney(player, SHIFT_PAY);
    player->workedToday = 1;
    updateEnergy(player, -25);
    updateHappiness(player, -5);

    char msg[200];
    snprintf(msg, sizeof(msg),
             "You completed an 8-hour shift!\nSalary received: +PHP %d\n(-25 Energy, -5 Happiness)",
             SHIFT_PAY);
    PlaySfxSafe(gameAudio.sfxShiftDone);
    showNoticeScreen("WORK SHIFT COMPLETED", msg, GREEN);
    return 1;
}

void day8Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_STOCKROOM);
    showDialogue("Narrator",
                 "Lunes. Pinalitan na ni Mika ang uniform mo sa stockroom. Hindi ka na XS na nakasuot ng damit ni tatay.");

    ChangeBackground(&currentBg, IMG_BG_COUNTER);
    showDialogue("Mika", "Good morning! Today, ikaw na sa cashier. Like, the real one. May totoong pera.");
    showDialogue(player->name, "Totoong pera. Bilang taong may kaunting pera, nanginginig ako.");
    showDialogue("Mika", "HAHAHA breathe. Compute, check, tapos ibigay. In that order.");
    showDialogue("Sir Dante", "Ang cashier ang pinakamahalagang pwesto. Kapag kulang ang drawer, kulang din ang sahod mo. Hindi ako nagbibiro.");

    cashierChallenge(player);
    ChangeBackground(&currentBg, IMG_BG_COUNTER);

    if (player->drawerShort > 0)
    {
        showDialogue("Narrator", "Pagsara ng shift, binilang ni Sir Dante ang drawer. Tumigil siya. Binilang ulit.");
        showDialogue("Sir Dante", "May error sa transaction. Kinaltasan ka na ng PHP 30.");
        showDialogue("Mika", "Sir, ako po ang nag-assist sa counter kanina. Ako po ang may kasalanan.");
        showDialogue("Narrator", "Hindi totoo 'yon. Alam mo. Alam din ni Mika na alam mo.");

        const char *honestyOpts[] = {
            "\"Hindi po, sir. Ako po ang nagkamali.\"",
            "Tumahimik na lang."};
        int choice = showChoicePrompt("Ano ang gagawin mo?", honestyOpts, 2);

        if (choice == 1)
        {
            player->bossTrust += 2;
            player->mikaBond += 1;
            showDialogue("Sir Dante", "Hindi ko tinanong kung sino ang nagkamali. Gusto ko lang malaman kung sino ang magsasabi ng totoo. Ikaw 'yon.");
            showDialogue("Mika", "Why would you do that? Ang corny mo. Pero, like... thank you.");
        }
        else
        {
            player->bossTrust -= 1;
            updateHappiness(player, -3);
            showDialogue("Sir Dante", "Mika, hindi ikaw ang nasa counter. Pero sige. Ikaw ang magsasara ng drawer buong linggo.");
            showDialogue("Narrator", "Hindi ka komportable. Mas mabigat pala ang kunsensya kaysa sa PHP 30.");
        }
    }
    else
    {
        showDialogue("Sir Dante", "Walang kulang. Ayos.");
        showDialogue("Narrator", "Ngumiti si Sir Dante. Halos hindi mo napansin, pero meron.");
    }

    showDialogue("Narrator", "Natapos ang walong oras. Nag-abot si Sir Dante ng sobre.");

    if (completeWorkShift(player))
    {
        showDialogue(player->name, "PHP 610. Kung kailangan ko pa ng ulam, ito na 'yon.");
    }

    showNoticeScreen("DAY 8 COMPLETE", "Cashier debut complete!", GOLD);
}

// ============================================================================
// DAYS 9 TO 14
// ============================================================================
void day9Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_CLASSROOM);
    showDialogue("Narrator",
                 "Martes. Pagpasok ng professor, nag-abot siya ng listahan: printed materials, folder, at project supplies. Parang bill ng Meralco, pero academic.");
    showDialogue(player->name,
                 "Sir, pwede po bang PDF na lang? Hindi PDF ang pinapakain ko sa sarili ko.");
    showDialogue("Professor", "Printed. Next meeting.");
    showDialogue("Jelo",
                 "Bro, sheesh, PHP 5 per page tapos twenty pages? Lowkey masakit sa bulsa. Share na lang tayo sa isang set?");

    const char *opts[] = {
        "Buy complete supplies - PHP 100 (+8 Happiness)",
        "Buy basic supplies - PHP 50 (+3 Happiness)",
        "Split one set with Jelo - PHP 30 (+1 Friendship, +5 Happiness)",
        "Borrow a classmate's notes - PHP 0 (-5 Happiness, -5 Energy)"};

    char prompt[160];
    bool done = false;

    while (!done)
    {
        snprintf(prompt, sizeof(prompt), "School Supplies Choice (Money: PHP %d):", player->money);
        int choice = showChoicePrompt(prompt, opts, 4);

        if (choice == 1)
        {
            if (spendMoney(player, 100))
            {
                updateHappiness(player, 8);
                showNoticeScreen("SUPPLIES", "Kumpleto ang gamit mo. (-PHP 100, +8 Happiness)", GREEN);
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else if (choice == 2)
        {
            if (spendMoney(player, 50))
            {
                updateHappiness(player, 3);
                showNoticeScreen("SUPPLIES", "Basic lang ang gamit mo, pero pasok na sa budget. (-PHP 50, +3 Happiness)", GREEN);
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else if (choice == 3)
        {
            if (spendMoney(player, 30))
            {
                player->friendship += 1;
                updateHappiness(player, 5);
                showDialogue("Jelo", "Bro, ikaw na best friend ko forever. Libre na kita next time. Charot, hindi ako makakalibre.");
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else
        {
            updateHappiness(player, -5);
            updateEnergy(player, -5);
            showNoticeScreen("SUPPLIES", "Nag-photocopy ka ng notes sa mismong kamay. Libre, pero masakit sa kamay at sa pride.", ORANGE);
            done = true;
        }
    }

    showNoticeScreen("DAY 9 COMPLETE", "School expenses handled!", GOLD);
}

void day10Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_COUNTER);
    showDialogue("Narrator", "Miyerkules. Pagbukas ng branch, parang may sale ng libreng pagkain. Puno ang pila.");
    showDialogue("Mika", "Okay, so like, today is not the day to have feelings. Ang daming customers. Let's gooo.");
    showDialogue(player->name, "Wala akong feelings. Wala akong pera. Kaya ko 'to.");
    showDialogue("Sir Dante", "Isang order sa isang pagkakataon. Magaling ka kung walang reklamo.");

    if (completeWorkShift(player))
    {
        showDialogue("Narrator", "Bago magsara, may matandang customer na nag-abot ng PHP 50. 'Para sa'yo 'yan, iho. Ang bilis mo kasi.'");
        showDialogue("Mika", "Wait, sa branch natin, tip jar rule: lahat ng tip, para sa buong crew. Pero like, ikaw ang nag-abot ng order, so ikaw ang bahala.");

        const char *tipOpts[] = {
            "Ilagay sa tip jar para sa buong crew.",
            "Itago sa bulsa. (+PHP 50)"};
        int choice = showChoicePrompt("What will you do with the PHP 50 tip?", tipOpts, 2);

        if (choice == 1)
        {
            player->bossTrust += 1;
            player->mikaBond += 1;
            updateHappiness(player, 3);
            showDialogue("Mika", "Hala, ikaw lang yata ang nag-drop ng tip na hindi ko pinilit. Honestly? Parang... ang cute. Ang weird nito.");
        }
        else
        {
            updateMoney(player, 50);
            player->bossTrust -= 1;
            updateHappiness(player, -2);
            showDialogue("Narrator", "Walang nakakita. Siguro. Pero may CCTV sa kisame, at mas nakakatakot si Sir Dante kaysa sa CCTV.");
        }
    }
    else
    {
        showDialogue("Narrator", "Umuwi kang pagod at walang sahod. Nag-text si Mika: 'Rest ka muna, bestie. Walang judgment.'");
    }

    showDialogue("Mika", "Anyway! Para sa break natin, nag-quiz ako. Budget or Bust. Gawa ko 'to for myself, pero sige, you try.");
    showDialogue(player->name, "Quiz sa budget? Eh 'yung budget ko nga, hindi ko pa nahahanap.");

    financialQuizEasy(player);
    showNoticeScreen("DAY 10 COMPLETE", "Busy shift and quiz complete!", GOLD);
}

void day11Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_CAMPUS_HALLWAY);
    SetSceneLayers(false, true);
    PlaySfxSafe(gameAudio.sfxPhoneNotif);
    showDialogue("Narrator", "Huwebes. Nag-ping ang group chat nang labing-apat na beses. Pare-pareho ang laman: pera.");
    showDialogue("Renz", "Guys, contribution for project materials. PHP 100 each. Deadline today. No hulugan.");
    SetSceneLayers(false, false);
    showDialogue("Narrator", "Pagkatapos ng class, hinila ka ni Jelo sa gilid ng hallway.");
    showDialogue("Jelo", "Bro... wala akong PHP 100 ngayon. Pwede mo ba akong i-cover? Babawi ako, promise sa Diyos.");
    showDialogue(player->name, "Pare, kahapon pa kita nakikitang naka-sunglasses. Saan napunta ang pera mo?");
    showDialogue("Jelo", "Lowkey may pinagkakakitaan ako. Online. Basta, pera-pera lang. Ikukuwento ko later.");
    showDialogue("Narrator", "Hindi mo alam kung maniniwala ka o kakabahan ka.");

    const char *opts[] = {
        "Pay your share only - PHP 100",
        "Pay your share and Jelo's - PHP 200 (+1 Friendship)",
        "Pay half and promise the rest tomorrow - PHP 50",
        "Offer to make the slides instead - PHP 0 (-10 Energy)"};

    char prompt[160];
    bool done = false;
    while (!done)
    {
        snprintf(prompt, sizeof(prompt), "Group Project Contribution (Money: PHP %d):", player->money);
        int choice = showChoicePrompt(prompt, opts, 4);

        if (choice == 1)
        {
            if (spendMoney(player, 100))
            {
                updateHappiness(player, 3);
                showDialogue("Jelo", "Okay lang, bro. Ako na bahala sa share ko. Pramis.");
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else if (choice == 2)
        {
            if (spendMoney(player, 200))
            {
                player->friendship += 1;
                updateHappiness(player, 5);
                showDialogue("Jelo", "Bro... seryoso? Utang na loob ko 'to. Hindi ko 'to makakalimutan.");
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else if (choice == 3)
        {
            if (spendMoney(player, 50))
            {
                updateHappiness(player, -3);
                showDialogue("Renz", "Okay, pero bukas na ang kalahati. Hindi pwedeng wala.");
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else
        {
            updateEnergy(player, -10);
            updateHappiness(player, 2);
            showDialogue("Renz", "Sige, ikaw ang gagawa ng slides. Pero perfect ha, hindi pwedeng may typo.");
            done = true;
        }
    }

    showNoticeScreen("DAY 11 COMPLETE", "Group project contribution sorted!", GOLD);
}

void day12Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_STREET_FOOD);
    showDialogue("Narrator", "Biyernes. Pagkalabas ng school, amoy fishball ang buong kalsada. Mas malakas pa 'yon sa self-control mo.");
    showDialogue("Jelo", "Bro, treat yourself! Self-care is not selfish. Lowkey lifestyle 'yan.");
    showDialogue(player->name, "Ang self-care ko, matulog nang walang alarm. Hindi fishball.");

    const char *opts[] = {
        "Street food - PHP 40 (+5 Energy, +5 Happiness)",
        "Milk tea and fried chicken - PHP 120 (+8 Energy, +12 Happiness)",
        "Save your money - PHP 0"};

    char prompt[160];
    bool done = false;
    while (!done)
    {
        snprintf(prompt, sizeof(prompt), "Treat Yourself? (Money: PHP %d):", player->money);
        int choice = showChoicePrompt(prompt, opts, 3);

        if (choice == 1)
        {
            if (spendMoney(player, 40))
            {
                updateEnergy(player, 5);
                updateHappiness(player, 5);
                showNoticeScreen("TREAT", "Isaw, fishball, kikiam. (-PHP 40, +5 Energy, +5 Happiness)", GREEN);
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else if (choice == 2)
        {
            if (spendMoney(player, 120))
            {
                updateEnergy(player, 8);
                updateHappiness(player, 12);
                showNoticeScreen("TREAT", "Milk tea and fried chicken! (-PHP 120, +8 Energy, +12 Happiness)", GREEN);
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else
        {
            showDialogue("Jelo", "Wow. Discipline arc. Respect. Pero lowkey nakakatakot ka.");
            done = true;
        }
    }

    showDialogue("Jelo", "Sige, hindi ko na kayo gigisingin. May bago kasi akong sideline, 'pera-pera online'. Kapag lumago, ililibre kita ng kahit ano.");
    showDialogue("Narrator", "Nag-vibrate ang phone mo. Text mula sa unknown number. Parang ginawa ng taong hindi marunong mag-spell ng 'congratulations'.");

    scamDetectiveEasy(player);
    showNoticeScreen("DAY 12 COMPLETE", "Friday wrapped up!", GOLD);
}

void day13Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_BEDROOM);
    SetSceneLayers(false, true);
    PlaySfxSafe(gameAudio.sfxPhoneNotif);
    showDialogue("Narrator", "Sabado. Nag-vibrate ang phone mo habang nakahiga ka pa.");
    showDialogue("Mika", "Hiii! Sorry, early, pero like, need namin ng extra crew today. PHP 610 ulit. Ikaw ang first na naisip ko, promise.");
    SetSceneLayers(false, false);
    showDialogue(player->name, "'Ako ang first na naisip.' Alam mo bang ang mahal ng tatlong salitang 'yan?");
    showDialogue("Narrator", "Isang linggo na naman. Trabaho o pahinga? Pareho mong kailangan.");

    weekendChoice(player);

    if (player->workedToday == 1)
    {
        ChangeBackground(&currentBg, IMG_BG_BRANCH_FRONT);
        SetBackgroundTint((Color){255, 195, 165, 255}); // Branch front: evening tint
        SetSceneLayers(true, false);                     // Black SUV layer on bg_branch_front
        PlaySfxSafe(gameAudio.sfxSuv);
        showDialogue("Narrator", "Pagkatapos ng shift, may itim na SUV na pumarada sa labas ng branch. May driver na naka-polo. Biglang yumuko si Mika sa likod ng counter.");
        showDialogue("Mika", "Don't look! Don't look! Please. Isipin mo, wala kang nakita.");
        showDialogue(player->name, "Mika, ang laki ng SUV. Anong order 'yan, bulk?");
        showDialogue("Mika", "Wrong branch lang siya. Wrong person. Wrong everything. Anyway, ang saya ng shift!");
        showDialogue("Narrator", "Sa gilid, hinihilot ni Sir Dante ang parehong malinis na counter sa loob ng limang minuto. Wala siyang sinabi, pero hindi niya inalis ang tingin sa SUV.");
        SetSceneLayers(false, false);
        SetBackgroundTint(WHITE);
    }
    else
    {
        SetSceneLayers(false, true);
        showDialogue("Narrator", "Habang nagpapahinga ka, nag-text si Mika: 'Ang tahimik dito, ngl. Wait, 'wag mong i-take ng weird, ha.'");
        SetSceneLayers(false, false);
    }

    showNoticeScreen("DAY 13 COMPLETE", "Saturday complete!", GOLD);
}

void day14Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_GROCERY);
    showDialogue("Narrator", "Linggo. Namili kayo ni Jelo sa palengke dahil may nag-text sa kanya: 'Tipid week, bro.'");
    showDialogue("Jelo", "Bro, may PHP 150 tayo para sa pagkain. Spend wisely. Charot, ako lang yata ang hindi marunong.");

    budgetShoppingEasy(player);

    showDialogue("Narrator", "Habang nakapila sa tindahan ng itlog, itinaas ni Jelo ang phone niya. Nakangiti siya nang sobrang laki.");
    showDialogue("Jelo", "Bro, tingnan mo! PHP 800 ang kita ko today sa app. Hindi ako nagpapatawa. Invite kita, madali lang.");

    const char *opts[] = {
        "\"Pare, ingat ka. Kapag sobrang bilis ng pera, may kapalit 'yan.\"",
        "\"Patingin nga. Paano 'yan gumagana?\"",
        "\"PHP 800? Ako, PHP 800 ang sahod ko sa isang araw. Pero pagod.\""};
    int choice = showChoicePrompt("How do you respond to Jelo's 'app earnings'?", opts, 3);

    if (choice == 1)
    {
        player->friendship += 1;
        showDialogue("Jelo", "Haha, ang corny mo, bro. Pero sige, maingat ako. Pramis.");
    }
    else if (choice == 2)
    {
        showDialogue("Jelo", "Basta mag-deposit ka lang tapos mag-invite ng tatlong friends. Boom, kita agad!");
        showDialogue("Narrator", "Parang may pamilyar kang naririnig na kwento sa isang scam awareness seminar.");
    }
    else
    {
        updateHappiness(player, 3);
        showDialogue("Jelo", "HAHAHA! Fair point. Pero lowkey, mas sulit ako. Wala akong pagod.");
    }

    showDialogue("Narrator", "Natapos ang gala. Ngayon, kailangan mong pagpasyahan kung paano mo gagamitin ang natitirang Linggo.");
}

// ============================================================================
// DAYS 15 TO 21
// ============================================================================
void day15Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_QUIZ_DESK);
    showDialogue("Narrator", "Lunes. Kalahati na ng 30-day challenge. Binuksan mo ang notebook kung saan mo isinusulat ang lahat ng gastos mo.");
    showDialogue(player->name, "Fifteen days na. Sana hindi pa ako nakakalimutan ng pera ko.");

    char checkBuf[512];
    snprintf(checkBuf, sizeof(checkBuf),
             "Current Money: PHP %d\nTotal Earnings: PHP %d | Total Expenses: PHP %d\nSavings Target: PHP %d\nPace: %s",
             player->money, player->totalEarnings, player->totalExpenses, SAVINGS_TARGET,
             (player->money >= SAVINGS_TARGET / 2) ? "On pace! Keep protecting your savings." : "Behind pace! Consider weekend shifts.");
    showNoticeScreen("MID-MONTH FINANCIAL CHECK", checkBuf, GOLD);

    ChangeBackground(&currentBg, IMG_BG_CAMPUS_HALLWAY);
    showDialogue("Mika", "Halfway na tayo! Like, I'm proud of you. Hindi ko alam kung bakit proud ako. Basta proud.");
    showDialogue("Narrator", "Habang nagre-ready ka umuwi, nakatayo si Jelo sa labas ng gate. Hindi siya naka-sunglasses. Ngayon lang.");

    if (player->friendship >= 2)
        showDialogue("Jelo", "Bro... nahihiya na ako sa'yo. Ang dami mo nang naitulong. Pero kulang pa rin ng PHP 500 ang tuition ko. Babayaran kita, promise sa Diyos.");
    else
        showDialogue("Jelo", "Bro... may favor sana ako. Kulang ng PHP 500 ang tuition ko. Babayaran kita, promise.");

    const char *loanOpts[] = {
        "Lend PHP 500 (+2 Friendship, +5 Happiness)",
        "Lend PHP 200 (+1 Friendship)",
        "Say sorry, you need your savings (-1 Friendship, -5 Happiness)"};

    char prompt[160];
    bool done = false;
    while (!done)
    {
        snprintf(prompt, sizeof(prompt), "Jelo needs PHP 500 for tuition (Money: PHP %d):", player->money);
        int choice = showChoicePrompt(prompt, loanOpts, 3);

        if (choice == 1)
        {
            if (spendMoney(player, 500))
            {
                player->loanedToJelo = 500;
                player->friendship += 2;
                updateHappiness(player, 5);
                showDialogue("Jelo", "Utang na loob ko 'to, bro. Hindi ko 'to makakalimutan.");
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else if (choice == 2)
        {
            if (spendMoney(player, 200))
            {
                player->loanedToJelo = 200;
                player->friendship += 1;
                showDialogue("Jelo", "Kahit ito lang, malaking tulong na. Salamat, bro.");
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else
        {
            player->friendship -= 1;
            updateHappiness(player, -5);
            showDialogue("Jelo", "Ah... okay lang, bro. Intindihin ko. Hindi ka obligado.");
            showDialogue("Narrator", "Umalis siyang nakangiti. Pero hindi 'yon ang ngiti ni Jelo na kilala mo.");
            done = true;
        }
    }

    showNoticeScreen("DAY 15 COMPLETE", "Halfway through the 30-day challenge!", GOLD);
}

void day16Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_CAMPUS_HALLWAY);
    SetSceneLayers(false, true);
    PlaySfxSafe(gameAudio.sfxPhoneNotif);
    showDialogue("Narrator", "Martes. Bukas na ang presentation. Pagbukas mo ng group chat, ang huling message ay galing pa kahapon: 'Seen by 6.'");
    SetSceneLayers(false, false);
    showDialogue("Jelo", "Bro, si Renz, wala pang nagagawa sa part niya. Lowkey ako rin, pero at least ako, aaminin ko.");
    showDialogue("Narrator", "Nakita mo si Renz sa hallway. Naka-headphones, chill na chill.");

    const char *opts[] = {
        "Gawin mo na ang part niya. (-15 Energy, -3 Happiness)",
        "Kausapin si Renz nang mahinahon. (-3 Energy, +1 Friendship, +2 Happiness)",
        "I-report kay Professor. (-5 Happiness)"};
    int choice = showChoicePrompt("Renz hasn't done his part for tomorrow's presentation:", opts, 3);

    if (choice == 1)
    {
        updateEnergy(player, -15);
        updateHappiness(player, -3);
        showDialogue(player->name, "Okay. Ako na lang. Kasi ang grade, grade pa rin.");
        showDialogue("Narrator", "Natapos mo ang part ni Renz. Hindi siya nagpasalamat. Hindi mo alam kung ikaw ang mabait o ikaw ang tanga.");
    }
    else if (choice == 2)
    {
        updateEnergy(player, -3);
        player->friendship += 1;
        updateHappiness(player, 2);
        showDialogue(player->name, "Pare, kailangan ka namin bukas. Isang slide lang. Kaya mo 'yan.");
        showDialogue("Renz", "Ay, oo nga pala. Sige, gagawin ko na. Sorry, nawala sa isip ko.");
        showDialogue("Jelo", "Sheesh, bro. Hindi mo sinigawan, pero nag-work. Respect.");
    }
    else
    {
        updateHappiness(player, -5);
        showDialogue("Professor", "Mr. Renz, magkakaroon ka ng individual score. Group, ituloy ninyo.");
        showDialogue("Narrator", "Natapos ang problema. Pero malamig na ang tingin ng buong barkada sa'yo buong hapon.");
    }

    showDialogue("Narrator", "Natutunan mo ngayon na ang oras at lakas ay pera rin. At minsan, mas mahal pa.");
    showNoticeScreen("DAY 16 COMPLETE", "Presentation prep complete!", GOLD);
}

void day17Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_COUNTER);
    showDialogue("Narrator", "Miyerkules. Pagpasok mo sa branch, may nakapaskil na bagong notice: 'Dagdag na promo. Dagdag na customer. Dagdag na stress.'");
    showDialogue("Mika", "Okay, bestie. Today is a no-excuses day. Ikaw sa cashier ulit, ha.");
    showDialogue("Sir Dante", "Maraming customer. Maraming pera. Maraming pwedeng magkamali.");

    if (player->energy >= MIN_SHIFT_ENERGY + 5)
    {
        cashierChallengeMedium(player);
        ChangeBackground(&currentBg, IMG_BG_COUNTER);
        completeWorkShift(player);

        ChangeBackground(&currentBg, IMG_BG_SIDEWALK);
        PlayBgm(BGM_MIKA);
        showDialogue("Narrator", "Natapos ang shift. Paglabas mo, hinihintay ka ni Mika sa tapat ng pinto, hawak ang dalawang iced tea.");
        showDialogue("Mika", "Hindi ko naman bibilhin 'to for you. Sobra lang. Sobrang... random. Hehe.");

        const char *teaOpts[] = {
            "\"Salamat. Hindi 'sobra' 'yan, intensyon 'yan.\"",
            "\"Sige, tatanggapin ko. Pero ako ang bahala sa susunod.\"",
            "\"Sana all, may sobra!\""};
        int choice = showChoicePrompt("Mika offers you an extra iced tea:", teaOpts, 3);

        if (choice == 1)
        {
            player->mikaBond += 2;
            updateHappiness(player, 6);
            showDialogue("Mika", "Ew, ang corny. Pero okay. Medyo kinilig ako. Konti lang. Parang 3 percent.");
        }
        else if (choice == 2)
        {
            player->mikaBond += 1;
            updateHappiness(player, 4);
            showDialogue("Mika", "Deal! Pero hindi mo ako pwedeng ilibre sa mamahalin, ha. Tipid vibes tayo.");
        }
        else
        {
            player->mikaBond += 1;
            updateHappiness(player, 2);
            showDialogue("Mika", "HAHAHA! Sana all talaga. Charot. Cheers!");
        }
    }
    else
    {
        showDialogue("Sir Dante", "Umuwi ka muna. Hindi kita papayagang humawak ng pera nang ganyan kapagod.");
        showDialogue("Narrator", "Umuwi kang walang sahod. Si Mika, nag-text: 'Magpahinga ka. Sa'yo pa rin ang schedule bukas.'");
    }

    showNoticeScreen("DAY 17 COMPLETE", "Mid-week shift finished!", GOLD);
}

void day18Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_EVENT_VENUE);
    showDialogue("Narrator", "Huwebes. May class event: team-building sa labas ng campus. May shirt, may pagkain, may bayad.");
    showDialogue("Jelo", "Bro, sheesh, sumali tayo! Core memory 'to. Lowkey, kailangan ko rin ng distraction.");

    const char *opts[] = {
        "Join with full contribution - PHP 100 (-5 Energy, +15 Happiness, +1 Friendship)",
        "Join with a smaller contribution - PHP 50 (-5 Energy, +8 Happiness)",
        "Skip the activity - PHP 0 (+5 Energy, -4 Happiness)"};

    char prompt[160];
    bool done = false;
    while (!done)
    {
        snprintf(prompt, sizeof(prompt), "Class Team-Building Event (Money: PHP %d):", player->money);
        int choice = showChoicePrompt(prompt, opts, 3);

        if (choice == 1)
        {
            if (spendMoney(player, 100))
            {
                updateEnergy(player, -5);
                updateHappiness(player, 15);
                player->friendship += 1;
                showNoticeScreen("TEAM BUILDING", "May shirt ka, may picture ka, may tawa ka. (-PHP 100, +15 Happiness)", GREEN);
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else if (choice == 2)
        {
            if (spendMoney(player, 50))
            {
                updateEnergy(player, -5);
                updateHappiness(player, 8);
                showNoticeScreen("TEAM BUILDING", "Baon ang kinain mo, pero kasama ka sa group photo. (-PHP 50, +8 Happiness)", GREEN);
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else
        {
            updateEnergy(player, 5);
            updateHappiness(player, -4);
            showNoticeScreen("RESTED", "Natulog ka maghapon. (+5 Energy, -4 Happiness)", SKYBLUE);
            done = true;
        }
    }

    ChangeBackground(&currentBg, IMG_BG_BEDROOM);
    showDialogue("Narrator", "Pag-uwi, bukas ang laptop mo. Sa notebook, may nakasulat na 'savings: 1,200'. Dalawang bagay ang nakaharap sa'yo: proyekto at gadget.");

    financialQuizMedium(player);
    showNoticeScreen("DAY 18 COMPLETE", "Thursday complete!", GOLD);
}

void day19Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_STREET_HOME);
    showDialogue("Narrator", "Biyernes. Pauwi ka na nang biglang bumigay ang zipper ng bag mo. Nahulog ang notebook, ang calculator, at ang huling pandesal na ibinaon ni nanay.");
    showDialogue(player->name, "Ang bag ko, nag-resign na. Walang two-weeks notice.");
    showDialogue("Jelo", "Bro, RIP bag. Sheesh. Magpa-repair ka na, baka pati reviewer mo malaglag sa kalsada.");

    const char *bagOpts[] = {
        "Ipa-repair sa tailor - PHP 150 (+5 Happiness)",
        "I-DIY gamit ang safety pins at sinulid - PHP 20 (-3 Energy)",
        "Hiramin ang extra bag ni Jelo - PHP 0 (+1 Friendship, -2 Happiness)"};

    char prompt[160];
    bool done = false;
    while (!done)
    {
        snprintf(prompt, sizeof(prompt), "Broken Bag Zipper! (Money: PHP %d):", player->money);
        int choice = showChoicePrompt(prompt, bagOpts, 3);

        if (choice == 1)
        {
            if (spendMoney(player, 150))
            {
                updateHappiness(player, 5);
                showNoticeScreen("BAG REPAIRED", "Bago ang zipper, bago ang buhay. (-PHP 150, +5 Happiness)", GREEN);
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else if (choice == 2)
        {
            if (spendMoney(player, 20))
            {
                updateEnergy(player, -3);
                showNoticeScreen("BAG DIY", "May safety pin na ang bag mo. (-PHP 20, -3 Energy)", ORANGE);
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else
        {
            player->friendship += 1;
            updateHappiness(player, -2);
            showDialogue("Jelo", "Eto, bro, designer 'to. Limited edition.");
            showDialogue("Narrator", "May tatak na 'Guccci'. Tatlong 'c'.");
            done = true;
        }
    }

    ChangeBackground(&currentBg, IMG_BG_BEDROOM);
    SetBackgroundTint((Color){125, 135, 175, 255}); // Bedroom: night tint (Day 19)
    showDialogue("Narrator", "Gabi na. Nakahiga ka na nang mag-vibrate ang phone mo. Unknown number, may malaking message at mas malaking link.");
    showDialogue("Narrator", "Sa ibaba ng message, nakasulat: 'Referred by: Jelo'.");
    showDialogue(player->name, "Si Jelo? Bakit niya ako ni-refer dito?");

    scamDetectiveMedium(player);

    ChangeBackground(&currentBg, IMG_BG_BEDROOM);
    SetBackgroundTint((Color){125, 135, 175, 255});
    SetSceneLayers(false, true);
    PlaySfxSafe(gameAudio.sfxPhoneNotif);
    showDialogue("Narrator", "Nag-vibrate ulit ang phone mo. Text mula kay Jelo: 'bro, wag mo muna i-open yung link. pasensya na. pag-usapan natin.'");

    const char *jeloMsgOpts[] = {
        "\"Pare, ayos ka lang? Hindi mo kailangang harapin 'yan mag-isa.\"",
        "\"Ano 'to, Jelo?! Bakit mo ako ni-refer sa ganito?!\"",
        "Basahin lang. Hindi sumagot."};
    int choice = showChoicePrompt("How do you reply to Jelo?", jeloMsgOpts, 3);

    if (choice == 1)
    {
        player->friendship += 1;
        updateHappiness(player, 2);
        showDialogue("Jelo", "...Salamat, bro. Hindi ko deserve 'yan. Pero salamat.");
    }
    else if (choice == 2)
    {
        player->friendship -= 1;
        updateHappiness(player, -3);
        showDialogue("Jelo", "Tama ka. Sorry, bro. Sorry talaga.");
    }
    else
    {
        updateHappiness(player, -2);
        showDialogue("Narrator", "Seen. Hindi ka nag-reply. Hindi ka rin nakatulog.");
    }
    SetSceneLayers(false, false);
    SetBackgroundTint(WHITE);

    showNoticeScreen("DAY 19 COMPLETE", "Friday night ended with questions about Jelo...", GOLD);
}

void day20Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_STOCKROOM);
    PlayBgm(BGM_MIKA);
    showDialogue("Narrator", "Sabado ng umaga. Nag-text si Mika: 'Pwede ka bang pumasok nang maaga? Hindi shift. Pang-ayos lang ng stockroom. Libre kita breakfast, promise.'");
    showDialogue(player->name, "Libreng breakfast at stockroom. Parang trap, pero sige.");
    showDialogue("Narrator", "Sa stockroom, may naka-frame na litrato sa dingding, kalahating natatakpan ng mga karton. Family photo. May batang babaeng naka-braces at may asul na ribbon sa buhok.");
    showDialogue("Mika", "Don't look at that! Wait, may spider. Spider. Big. Dito. Oh my gosh.");
    showDialogue("Narrator", "Mabilis niyang isinabit ang calendar sa ibabaw ng litrato.");
    showDialogue(player->name, "Mika, wala namang spider.");
    showDialogue("Mika", "It's invisible. Very exclusive spider.");

    const char *opts[] = {
        "\"Mika, kamukha mo 'yung batang may braces.\"",
        "\"Sige, spider. Ako na ang magbubuhat ng karton, ikaw na sa spider.\"",
        "Hindi magtanong. Tahimik na magbuhat ng karton."};
    int choice = showChoicePrompt("How do you react in the stockroom?", opts, 3);

    if (choice == 1)
    {
        showDialogue("Mika", "Everyone looks like someone, okay? Anyway. Ang laki ng mga karton, ano?");
        updateHappiness(player, -1);
    }
    else if (choice == 2)
    {
        player->mikaBond += 1;
        updateHappiness(player, 4);
        showDialogue("Mika", "HAHAHA! Deal. Ikaw sa karton, ako sa spider. Teamwork!");
    }
    else
    {
        player->mikaBond += 2;
        updateHappiness(player, 5);
        showDialogue("Mika", "Thank you for not asking. Seryoso. Someday sasabihin ko sa'yo. Promise. Hindi pa lang ngayon.");
    }

    updateEnergy(player, -5);
    showDialogue("Narrator", "Natapos ang stockroom. Sabado pa rin, at hindi pa tapos ang desisyon mo para sa araw na 'to.");
}

void day21Story(struct Player *player)
{
    char message[180];
    ChangeBackground(&currentBg, IMG_BG_BEDROOM);
    SetBackgroundTint((Color){145, 155, 190, 255}); // Bedroom: night/dim reflection tint (Day 21)

    showDialogue("Narrator", "Linggo. Tatlong linggo na. Nakahiga ka, nakatitig sa kisame, at nagbibilang ng pera na hindi pa pumapasok.");
    SetSceneLayers(false, true);
    PlaySfxSafe(gameAudio.sfxPhoneNotif);
    showDialogue("Narrator", "Binuksan mo ang group chat. Tahimik si Jelo mula pa kagabi. Ang huling post niya: litrato ng bagong sapatos. Binura pagkalipas ng isang oras.");
    SetSceneLayers(false, false);

    if (player->loanedToJelo > 0)
    {
        snprintf(message, sizeof(message),
                 "Hindi ko pa nakikita ang PHP %d na hiniram niya. Pero mas inaalala ko kung okay ba siya.",
                 player->loanedToJelo);
        showDialogue(player->name, message);
    }
    else
    {
        showDialogue(player->name, "Si Jelo na laging may sagot, biglang walang sagot. Hindi 'to normal.");
    }

    const char *opts[] = {
        "Puntahan si Jelo sa boarding house nila - PHP 30 (-5 Energy, +2 Friendship)",
        "Mag-message: \"Pare, kumain ka na?\" (+1 Friendship)",
        "Hayaan muna. Mamaya na lang. (-1 Friendship)"};

    char prompt[160];
    snprintf(prompt, sizeof(prompt), "Jelo is unusually quiet on Sunday (Money: PHP %d):", player->money);
    int choice = showChoicePrompt(prompt, opts, 3);

    if (choice == 1)
    {
        if (spendMoney(player, 30))
        {
            ChangeBackground(&currentBg, IMG_BG_JELO_DOOR);
            PlaySfxSafe(gameAudio.sfxKnock);
            PlaySfxSafe(gameAudio.sfxDoorOpen);
            updateEnergy(player, -5);
            player->friendship += 2;
            updateHappiness(player, 5);
            showDialogue("Narrator", "Binuksan ni Jelo ang pinto. Pula ang mata. Walang sunglasses, walang porma. Parang ibang tao.");
            showDialogue("Jelo", "Bro... hindi ko alam na pupunta ka. Okay lang ako. Ngl, hindi pa. Pero okay lang.");
            showDialogue("Jelo", "May aaminin ako sa'yo. Hindi pa ngayon. Pero malapit na.");
            ChangeBackground(&currentBg, IMG_BG_BEDROOM);
        }
        else
        {
            player->friendship += 1;
            updateHappiness(player, 1);
            showDialogue("Narrator", "Wala kang pamasahe. Nag-message ka na lang. 'Nandito lang ako, pare.' Hindi siya sumagot, pero na-seen niya agad.");
        }
    }
    else if (choice == 2)
    {
        player->friendship += 1;
        updateHappiness(player, 2);
        showDialogue("Jelo", "kumain na. salamat, bro. ikaw lang nagtanong.");
    }
    else
    {
        player->friendship -= 1;
        updateHappiness(player, 2);
        showDialogue("Narrator", "Natulog ka ulit. Paggising mo, walang bagong message. Hindi mo alam kung nakahinga ka o nagkamali.");
    }

    SetBackgroundTint(WHITE);
    showDialogue("Narrator", "Linggo pa rin. Pahinga o pera? Ikaw ang magpapasya.");
}

// ============================================================================
// DAYS 22 TO 30
// ============================================================================
void day22Story(struct Player *player)
{
    char message[220];
    ChangeBackground(&currentBg, IMG_BG_CLASSROOM);

    showDialogue("Narrator", "Lunes. Anunsyo ng instructor: exam sa Biyernes. Hindi 'baka'. Hindi 'siguro'. Biyernes.");
    showDialogue("Jelo", "Bro, review tayo mamaya? Lowkey kinakabahan ako. Hindi ako natulog kagabi, may inaayos lang sa app.");

    const char *opts[] = {
        "Buy a reviewer - PHP 100 (-5 Energy, +5 Happiness)",
        "Study with Jelo using free notes (-8 Energy, +6 Happiness, +1 Friendship)",
        "Sleep early and study tomorrow (+10 Energy, -3 Happiness)"};

    char prompt[160];
    bool done = false;
    while (!done)
    {
        snprintf(prompt, sizeof(prompt), "How will you prepare for Friday's exam? (Money: PHP %d):", player->money);
        int choice = showChoicePrompt(prompt, opts, 3);

        if (choice == 1)
        {
            if (spendMoney(player, 100))
            {
                updateEnergy(player, -5);
                updateHappiness(player, 5);
                showNoticeScreen("REVIEWER", "May reviewer ka, may highlighter ka, may pag-asa ka. (-PHP 100)", GREEN);
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else if (choice == 2)
        {
            updateEnergy(player, -8);
            updateHappiness(player, 6);
            player->friendship += 1;
            showDialogue("Narrator", "Habang nagre-review kayo, paulit-ulit tinitingnan ni Jelo ang phone niya. Nakakunot ang noo.");
            showDialogue("Jelo", "Pending pa rin... pending pa rin...");
            showDialogue(player->name, "Ano'ng pending?");
            showDialogue("Jelo", "Wala. Withdrawal lang. Ilang araw na. Okay lang 'yan.");
            done = true;
        }
        else
        {
            updateEnergy(player, 10);
            updateHappiness(player, -3);
            showNoticeScreen("EARLY SLEEP", "Natulog ka nang maaga. (+10 Energy, -3 Happiness)", SKYBLUE);
            done = true;
        }
    }

    showDialogue("Jelo", "Bro, grocery run tayo. Ikaw pumili ha. Wala akong cash ngayon. Nasa app lahat.");
    budgetShoppingMedium(player);

    ChangeBackground(&currentBg, IMG_BG_BEDROOM);
    snprintf(message, sizeof(message),
             "Mika: 'Bukas, rush hour. Kailangan ng at least %d energy ang cashier. Matulog ka nang maaga, bestie. Seryoso.'",
             MIN_SHIFT_ENERGY + 8);
    showDialogue("Narrator", message);
    showNoticeScreen("DAY 22 COMPLETE", "Exam prep and grocery run complete!", GOLD);
}

void day23Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_COUNTER);
    showDialogue("Narrator", "Martes. Pagdating mo sa branch, nakapila na ang mga customer hanggang labas. May bus ng estudyante na kakadating.");
    showDialogue("Sir Dante", "Rush hour. Lahat ng kamay, kailangan. Mika, cashier 2. Ikaw, cashier 1.");
    showDialogue(player->name, "Kaya ko 'to. Malapit nang matapos ang challenge.");

    if (player->energy >= MIN_SHIFT_ENERGY + 8)
    {
        showDialogue("Mika", "Dalawang customer, sunod-sunod. Compute, check, bigay. Breathe, bestie.");
        cashierChallengeHard(player);
        ChangeBackground(&currentBg, IMG_BG_COUNTER);
        completeWorkShift(player);
        updateHappiness(player, 3);

        showDialogue("Narrator", "Pagsara ng branch, nagpaalam ka na at lumabas. Pero naiwan ang phone mo sa locker, kaya bumalik ka.");

        if (player->drawerShort > 0)
        {
            showDialogue("Narrator", "Sa counter, nakatalikod si Mika. May hawak siyang sobre. Isa-isa niyang inilalagay ang pera sa drawer. Hindi 'yon galing sa tills.");
            showDialogue("Mika", "Oh my gosh! Hindi 'yan ano... like, nagbibilang lang ako. Counting. Very normal.");

            const char *mikaOpts[] = {
                "\"Hindi ko nakita 'yan. Pero salamat, Mika.\"",
                "\"Mika, ako ang nagkamali. Hindi mo kailangang magbayad.\"",
                "\"Sandali. Bakit ang laki ng pera sa wallet ng isang crew?\""};
            int choice = showChoicePrompt("What do you say to Mika?", mikaOpts, 3);

            if (choice == 1)
            {
                player->mikaBond += 2;
                updateHappiness(player, 3);
                showDialogue("Mika", "...You're the first person who didn't ask questions. Okay. Utang ko 'to sa'yo. Hindi pera. Utang na kwento.");
            }
            else if (choice == 2)
            {
                player->mikaBond += 1;
                player->bossTrust += 1;
                showDialogue("Mika", "Please, hayaan mo na lang. Akin 'yan. Choice ko 'yan. Hindi mo kasalanan na may nagkamali dito. Lahat naman tayo nagkakamali.");
            }
            else
            {
                player->mikaBond -= 1;
                updateHappiness(player, -2);
                showDialogue("Mika", "Not everyone with money is rich, okay? Minsan utang din 'yan. Never mind. Good night.");
            }
        }
        else
        {
            ChangeBackground(&currentBg, IMG_BG_STOCKROOM);
            PlayBgm(BGM_MIKA);
            PlaySfxSafe(gameAudio.sfxKnock);
            showDialogue("Narrator", "Papunta ka sa locker, may narinig kang boses sa stockroom. Si Mika, kausap ang phone niya. Hindi siya nakakakita sa'yo.");
            showDialogue("Mika", "No, Papa. I'm not coming home. Thirty days, remember? Sabi mo kaya ko, diba? Then let me.");

            const char *callOpts[] = {
                "Kumatok at magkunwaring walang narinig.",
                "Tahimik na umalis. Bukas na lang kayo mag-usap.",
                "\"Mika, narinig ko. Okay ka lang ba?\""};
            int choice = showChoicePrompt("You overhear Mika on the phone with 'Papa':", callOpts, 3);

            if (choice == 1)
            {
                player->mikaBond += 1;
                showDialogue("Mika", "Oh! Hi! Kanina ka pa ba diyan? Wala akong sinabi. Wala. Wala talaga.");
            }
            else if (choice == 2)
            {
                player->mikaBond += 2;
                updateHappiness(player, 3);
                showDialogue("Narrator", "Tahimik kang umalis. Kinabukasan, nakita mong may extra na kape sa locker mo. Walang note. Hindi mo kailangang magtanong.");
            }
            else
            {
                player->mikaBond += 1;
                showDialogue("Mika", "Okay, fine. Narinig mo na. May deal kami ng Papa ko. Thirty days. Sasabihin ko sa'yo, pero hindi pa ngayon. Please.");
            }
        }
    }
    else
    {
        showDialogue("Sir Dante", "Hindi ka pwede sa cashier ngayon. Kapag nagkamali ka, ako ang magbabayad. Umuwi ka, magpahinga, at bumalik kang buhay.");
        showDialogue("Narrator", "Umuwi kang walang sahod. Sa unang pagkakataon, naramdaman mong mas mahal pala ang pagod kaysa sa PHP 610.");
    }

    showDialogue("Narrator", "Hindi ka mananalo sa laban na 'to kung puro pagod ang puhunan mo. Pero kung wala kang sipag, wala ka ring pambili ng bukas.");
    showNoticeScreen("DAY 23 COMPLETE", "Rush hour shift finished!", GOLD);
}

void day24Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_CLASSROOM);
    showDialogue("Narrator", "Miyerkules. Presentation day. 7:30 AM ang call time. 7:45 na, wala pa si Jelo.");
    showDialogue("Renz", "Guys, nasaan si Jelo? Siya ang magpe-present ng last part.");
    showDialogue(player->name, "Baka na-traffic. Baka nag-overthink. Baka naging ghost.");
    showDialogue("Narrator", "Seen. Delivered. Walang reply. Sampung minuto na lang bago ang turn ng group ninyo.");

    const char *opts[] = {
        "Gawin mo ang part ni Jelo. (-12 Energy, +1 Friendship)",
        "Sabihin sa professor na absent si Jelo. (-1 Friendship)",
        "Tawagan si Jelo at pilitin siyang pumunta. (-3 Energy)"};
    int choice = showChoicePrompt("Jelo is late for presentation day!", opts, 3);

    if (choice == 1)
    {
        updateEnergy(player, -12);
        player->friendship += 1;
        updateHappiness(player, 2);
        showDialogue("Narrator", "Binasa mo nang mabilis ang slides ni Jelo, tapos nag-present ka na parang ikaw ang gumawa. Pagkatapos, nanginginig ang kamay mo, pero pasado.");
    }
    else if (choice == 2)
    {
        player->friendship -= 1;
        updateHappiness(player, -2);
        showDialogue("Professor", "Absent si Mr. Jelo? Individual score na lang siya. Group, ituloy ninyo.");
        showDialogue("Narrator", "Natapos ang presentation. Mabilis, malinis, at medyo malamig ang pakiramdam.");
    }
    else
    {
        updateEnergy(player, -3);
        if (player->friendship >= 3)
        {
            player->friendship += 1;
            updateHappiness(player, 4);
            showDialogue("Narrator", "Sumagot si Jelo sa pangatlong ring. Makalipas ang labinlimang minuto, dumating siyang humihingal, nakasuot ng parehong damit kahapon.");
            showDialogue("Jelo", "Sorry, bro! Late ako! Hindi ko alam kung paano ako nakarating dito!");
            showDialogue("Narrator", "Nag-present siya. Hindi perpekto, pero nandoon siya. At 'yon ang mahalaga.");
        }
        else
        {
            updateHappiness(player, -3);
            PlaySfxSafe(gameAudio.sfxPhoneRing);
            showDialogue("Narrator", "Walang sumagot. Dalawang beses kang tumawag, tatlong beses nag-text. Wala. Ikaw na lang ang nagpaliwanag sa professor.");
        }
    }

    showDialogue("Narrator", "Natapos ang presentation. Naramdaman mong hindi lang pera ang pinag-uusapan sa buhay-kolehiyo. Oras din, tiwala, at mga taong nawawala kapag kailangan mo sila.");
    showNoticeScreen("DAY 24 COMPLETE", "Presentation day finished!", GOLD);
}

void day25Story(struct Player *player)
{
    int remaining = SAVINGS_TARGET - player->money;
    int daysLeft = 30 - 25;
    int passive = daysLeft * (DAILY_ALLOWANCE - DAILY_UPKEEP);
    int stillNeeded = remaining - passive;

    ChangeBackground(&currentBg, IMG_BG_QUIZ_DESK);
    showDialogue("Narrator", "Huwebes. Limang araw na lang. Binuksan mo ang notebook kung saan mo isinusulat ang bawat gastos.");
    showDialogue(player->name, "Limang araw na lang. Kailangan kong malaman kung malapit na ako sa goal ko.");

    char finBuf[512];
    if (remaining <= 0)
    {
        snprintf(finBuf, sizeof(finBuf),
                 "Current Money: PHP %d / %d\nYou have already reached your savings target!",
                 player->money, SAVINGS_TARGET);
    }
    else if (stillNeeded <= 0)
    {
        snprintf(finBuf, sizeof(finBuf),
                 "Current Money: PHP %d | Remaining: PHP %d\nRemaining allowance minus daily upkeep can cover this if you avoid big losses!",
                 player->money, remaining);
    }
    else
    {
        snprintf(finBuf, sizeof(finBuf),
                 "Current Money: PHP %d | Remaining: PHP %d\nAfter 5 days of net allowance, you still need ~PHP %d (%d shift(s)).",
                 player->money, remaining, stillNeeded, (stillNeeded + SHIFT_PAY - 1) / SHIFT_PAY);
    }
    showNoticeScreen("DAY 25 FINANCIAL UPDATE", finBuf, GOLD);

    ChangeBackground(&currentBg, IMG_BG_DANTE_OFFICE);
    showDialogue("Narrator", "Bago ka makaalis, tinawag ka ni Sir Dante sa opisina. Isinara niya ang pinto.");

    if (player->bossTrust >= 5)
    {
        showDialogue("Sir Dante", "Halos isang buwan kitang minamasdan. Walang tinago. Walang dinaya. Walang palusot. Hindi ako nagbibigay ng bonus. Ngayon, nagbibigay ako.");
        updateMoney(player, 200);
        updateHappiness(player, 8);
        showNoticeScreen("PERFORMANCE BONUS", "Sir Dante awarded you a +PHP 200 bonus! (+8 Happiness)", GREEN);
    }
    else if (player->bossTrust >= 2)
    {
        showDialogue("Sir Dante", "Hindi ka perpekto. Pero hindi rin kita kailangang bantayan nang todo. Ituloy mo 'yan.");
        updateHappiness(player, 3);
    }
    else
    {
        showDialogue("Sir Dante", "May mga nakita ako. Hindi ko pa sasabihin kung ano. Gusto ko munang makita kung paano ka magtatapos.");
        updateHappiness(player, -5);
    }

    showDialogue("Narrator", "Pag-alis mo, naisip mong ang mga huling araw ay hindi na lang tungkol sa pera. Tungkol na rin ito sa kung sino ka kapag may nakatingin, at kapag wala.");

    financialQuizHard(player);
    showNoticeScreen("DAY 25 COMPLETE", "Five days left in the challenge!", GOLD);
}

void day26Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_CLASSROOM);
    showDialogue("Narrator", "Biyernes. Exam day. Dalawang oras ka nang gising bago pa tumunog ang alarm, kasi nagre-review ang utak mo kahit tulog.");
    showDialogue(player->name, "Sir, kung may partial credit sa kaba, perfect na ako.");

    if (player->energy >= 50)
    {
        updateHappiness(player, 8);
        showDialogue("Narrator", "Malinaw ang isip mo. Alam mo ang sagot sa halos lahat. Paglabas mo ng room, parang gumaan ang buong semestre.");
    }
    else if (player->energy >= 30)
    {
        showDialogue("Narrator", "Medyo malabo ang mga huling tanong, pero nairaos mo. Pasado siguro. Sana.");
    }
    else
    {
        updateHappiness(player, -6);
        showDialogue("Narrator", "Dalawang beses mong binasa ang parehong tanong. Hindi pa rin pumasok. Hindi pang-exam ang pagod mo ngayon.");
    }

    ChangeBackground(&currentBg, IMG_BG_STREET_HOME);
    showDialogue("Narrator", "Pauwi ka na nang may mag-pop na ad sa phone mo: 'Wireless earbuds accessory, 50 percent OFF, today only!' Sa kabilang tab, may keychain sa Divisoria stall: PHP 100.");
    showDialogue(player->name, "Deserve ko ba 'to? O naiimpluwensyahan lang ako ng algorithm?");

    const char *opts[] = {
        "Buy the gadget accessory - PHP 300 (+10 Happiness)",
        "Save your money - PHP 0 (+3 Happiness)",
        "Buy a small keychain gift for Mika - PHP 100 (+2 Mika Bond, +8 Happiness)"};

    char prompt[160];
    bool done = false;
    while (!done)
    {
        snprintf(prompt, sizeof(prompt), "Post-Exam Temptation (Money: PHP %d):", player->money);
        int choice = showChoicePrompt(prompt, opts, 3);

        if (choice == 1)
        {
            if (spendMoney(player, 300))
            {
                updateHappiness(player, 10);
                showNoticeScreen("PURCHASED", "Bago ang accessory mo. (-PHP 300, +10 Happiness)", GREEN);
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
        else if (choice == 2)
        {
            updateHappiness(player, 3);
            showNoticeScreen("SAVED", "Isinara mo ang tab. Mas malakas ang goal mo. (+3 Happiness)", SKYBLUE);
            done = true;
        }
        else
        {
            if (spendMoney(player, 100))
            {
                player->mikaBond += 2;
                updateHappiness(player, 8);
                showDialogue("Mika", "Wait, this is, like, so random. And so me. Ew. I love it. Don't tell anyone na kinilig ako.");
                done = true;
            }
            else
                showNoticeScreen("INSUFFICIENT FUNDS", "Not enough money!", RED);
        }
    }

    showNoticeScreen("DAY 26 COMPLETE", "Exam day complete!", GOLD);
}

void day27Story(struct Player *player)
{
    char message[220];
    ChangeBackground(&currentBg, IMG_BG_SIDEWALK);

    showDialogue("Narrator", "Sabado. Nag-text si Jelo: 'bro, pwede ba tayong magkita? sa tapat ng branch. wag mo muna sabihin kay mika.'");
    showDialogue("Narrator", "Nakaupo siya sa bangketa. Walang sunglasses. Walang pabango. Ang suot niya, parehong t-shirt mula Day 21.");
    showDialogue("Jelo", "Bro, may aaminin ako. Yung 'PHP 5,000 daily' na app? Doon napunta ang tuition ko. Lahat. Pati 'yung pinadala ni Mama.");
    showDialogue(player->name, "Pare...");
    showDialogue("Jelo", "Yung 'PHP 800 kita today' na pinakita ko sa'yo noong Linggo? Fake dashboard 'yon. Numbers lang sa screen. Wala akong nawi-withdraw.");
    showDialogue("Jelo", "Para ma-unlock ang withdrawal, kailangan kong mag-invite ng tatlong tao. Ikaw, si Renz, tapos isa pa. Ni-refer kita, bro. Alam kong mali. Pero desperado na ako.");

    if (player->loanedToJelo > 0)
    {
        snprintf(message, sizeof(message),
                 "At yung PHP %d na hiniram ko sa'yo? Pinang-deposit ko rin. Sorry. Sorry talaga.",
                 player->loanedToJelo);
        showDialogue("Jelo", message);
    }
    else
    {
        showDialogue("Jelo", "Hindi mo ako pinautang noon, at ngayon alam ko na kung bakit. Mas matalino ka sa akin.");
    }

    showDialogue("Jelo", "Yung sapatos, yung sunglasses, yung porma? Utang lahat. Tama ka noong Day 1, bro. Wala talagang laman 'tong wallet ko. Puro resibo.");

    const char *confOpts[] = {
        "\"Hindi mo kasalanan na naloko ka. Pero kasalanan mong hindi ka nagsabi. Tulungan kita.\"",
        "\"Ni-refer mo ako sa scam, Jelo. Hindi madaling kalimutan 'yon.\"",
        "Hindi sumagot. Umalis."};
    int choice = showChoicePrompt("How do you react to Jelo's confession?", confOpts, 3);

    if (choice == 1)
    {
        player->friendship += 2;
        updateHappiness(player, 3);
        showDialogue("Jelo", "Bro... hindi ko 'to deserve. Pero salamat. Promise, magbabago na ako.");
    }
    else if (choice == 2)
    {
        player->friendship -= 1;
        updateHappiness(player, -2);
        showDialogue("Jelo", "Tama ka. Hindi ko hinihinging kalimutan mo. Basta... huwag ka munang umalis.");
    }
    else
    {
        player->friendship -= 2;
        updateHappiness(player, -4);
        showDialogue("Narrator", "Tumalikod ka. Narinig mo siyang tumawag ng 'bro' nang isang beses. Hindi ka lumingon.");
    }

    showDialogue("Narrator", "Nag-vibrate ang phone mo. Parehong group, bagong mensahe: 'Recovery program! I-recover ang nawala mong pera. Kailangan lang ng bagong deposit.'");
    showDialogue("Jelo", "Kita mo? Pati ang pagkalugi ko, ginagawa nilang negosyo. Tingnan mo nga kung legit.");

    scamDetectiveHard(player);
    ChangeBackground(&currentBg, IMG_BG_SIDEWALK);
    showDialogue("Narrator", "Sabado pa rin. May desisyon ka pang haharapin para sa araw na 'to.");
}

void day28Story(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_BEDROOM);
    SetSceneLayers(false, true);
    PlaySfxSafe(gameAudio.sfxPhoneNotif);
    showDialogue("Narrator", "Linggo. Tahimik ang umaga. Nag-vibrate ang phone mo: group chat na 'BRANCH CREW'. Mula kay Sir Dante.");
    showDialogue("Sir Dante", "Lunes, 8 AM. Audit ng drawer. Lahat ng crew. Walang absent.");
    showDialogue(player->name, "Audit. Tatlong salitang nagpapahina ng tuhod ko.");
    showDialogue("Narrator", "Ilang minuto pagkatapos, may private message mula kay Mika: 'Are you awake? Ngl, kinakabahan ako para bukas. Hindi dahil sa drawer.'");

    const char *opts[] = {
        "\"Kahit ano'ng mangyari bukas, nandito ako.\"",
        "\"Mika, kung may kinalaman 'to sa mali ko sa drawer, sabihin mo na.\"",
        "\"Matulog ka na, bestie. Bukas na 'yan.\""};
    int choice = showChoicePrompt("How do you reply to Mika's message?", opts, 3);

    if (choice == 1)
    {
        player->mikaBond += 2;
        updateHappiness(player, 5);
        showDialogue("Mika", "...Don't say that kung hindi mo ibig sabihin. Kasi baka paniwalaan ko.");
    }
    else if (choice == 2)
    {
        player->mikaBond += 1;
        player->bossTrust += 1;
        showDialogue("Mika", "Bukas. Promise. Pero hindi mo kasalanan ang ginawa ko, ha. Choice ko 'yon.");
    }
    else
    {
        player->mikaBond += 1;
        updateHappiness(player, 2);
        showDialogue("Mika", "Okay, okay. Goodnight. Thank you for not making it weird.");
    }
    SetSceneLayers(false, false);

    showDialogue("Narrator", "Linggo pa rin. Pahinga o pera? Dalawang araw na lang ang natitira.");
}

void day29Story(struct Player *player)
{
    char message[256];
    ChangeBackground(&currentBg, IMG_BG_COUNTER);
    SetBackgroundTint((Color){215, 235, 255, 255}); // Counter: cool bright audit tint (Day 29)

    showDialogue("Narrator", "Lunes. Alas-otso. Bago pa magbukas ang branch, nakahilera ang buong crew sa harap ng cashier. Nasa gitna si Sir Dante, hawak ang makapal na folder.");
    PlaySfxSafe(gameAudio.sfxHeartbeat);
    showDialogue("Sir Dante", "Audit. Isang buwan ng drawer. Hindi ako magtatanong nang dalawang beses.");

    if (player->drawerShort > 0)
    {
        snprintf(message, sizeof(message),
                 "May mali sa sukli ngayong buwan. Kabuuang PHP %d. Kinaltasan na ng sahod ang nagkamali. Pero bawat error, may remake at refund. Hindi 'yon galing sa sahod. May ibang nagbayad.",
                 player->drawerShort);
        showDialogue("Sir Dante", message);
        showDialogue("Mika", "Sir, ako po. Lahat po ng error, sa akin po galing. Ako po ang nagbayad.");
        showDialogue("Sir Dante", "Mika. Hindi ikaw ang nasa cashier tuwing may error. Hindi ko sasabihin kung sino. Hayaan kong ang taong 'yon ang magsalita.");
        showDialogue("Narrator", "Tahimik ang buong branch. Nasa'yo ang lahat ng mata. Pati mata ni Mika, na pilit nagsasabing 'huwag'.");

        char opt1[128];
        snprintf(opt1, sizeof(opt1), "\"Ako po ang nagkamali, sir. Babayaran ko po kay Mika ang PHP %d.\"", player->drawerShort);
        const char *auditOpts[3] = {
            opt1,
            "\"Ako po, sir. Pero hayaan na po natin kay Mika.\"",
            "Tumahimik."};

        char prompt[160];
        snprintf(prompt, sizeof(prompt), "The Audit (Your money: PHP %d):", player->money);
        int choice = showChoicePrompt(prompt, auditOpts, 3);

        if (choice == 1)
        {
            if (spendMoney(player, player->drawerShort))
            {
                player->repaidMika = 1;
                player->bossTrust += 2;
                player->mikaBond += 2;
                updateHappiness(player, 5);
                showDialogue("Sir Dante", "Hindi ko tinanong kung sino ang nagkamali. Gusto ko lang malaman kung sino ang magsasabi ng totoo. Ikaw 'yon.");
                showDialogue("Mika", "Why would you do that? Ang corny mo. Pero... thank you. Seryoso.");
            }
            else
            {
                player->bossTrust += 1;
                player->mikaBond += 1;
                showDialogue("Narrator", "Binuksan mo ang GCash. Kulang ang laman. 'Babayaran ko po, hulugan,' sabi mo. Tumango si Sir Dante. Hindi pa tapos ang usapang 'to.");
            }
        }
        else if (choice == 2)
        {
            player->bossTrust += 1;
            showDialogue("Sir Dante", "Inamin mo. Pero hindi mo inayos. Tandaan mo 'yan.");
        }
        else
        {
            player->bossTrust -= 2;
            player->mikaBond -= 1;
            updateHappiness(player, -5);
            showDialogue("Mika", "Okay lang. Ako na. Sanay na ako.");
            showDialogue("Narrator", "Mas mabigat pala ang katahimikan kaysa sa kahit anong halaga.");
        }
    }
    else
    {
        player->repaidMika = 1;
        player->bossTrust += 1;
        player->mikaBond += 1;
        showDialogue("Sir Dante", "Walang kulang kahit piso. Hindi ko pa 'yan nakikita sa buwanang audit.");
        showDialogue("Mika", "Perfect drawer? Ngl, nakakainis ka. Pero, like, thank you for making my last week easy.");
        showDialogue(player->name, "Last week? Anong last week?");
        showDialogue("Mika", "Wala! Figure of speech. Very figurative.");
    }

    showDialogue("Sir Dante", "Bukas, may bisita. Magpa-plantsa kayo ng uniporme. Lahat.");
    showDialogue("Narrator", "Pag-uwi mo, may PHP 250 na natitira sa bulsa para sa araw na 'to. Kailangan ng matinong plano.");

    budgetShoppingHard(player);
    showNoticeScreen("DAY 29 COMPLETE", "Audit complete! Tomorrow is Day 30.", GOLD);
}

void day30Story(struct Player *player)
{
    int mikaStays = 1;
    char message[256];
    ChangeBackground(&currentBg, IMG_BG_BRANCH_FRONT);
    SetSceneLayers(true, false); // Black SUV layer on bg_branch_front (Day 30 reveal)
    PlaySfxSafe(gameAudio.sfxSuv);

    showDialogue("Narrator", "Martes. Ikatatlumpung araw. Malinis ang sahig, pantay ang mga tray, at naka-plantsa ang uniporme ni Sir Dante. Pati ang hangin, parang naka-formal.");
    showDialogue("Sir Dante", "Walang tanong. Tumayo ka lang nang diretso. At sabihin mo ang totoo, kahit ano'ng itanong.");
    showDialogue("Narrator", "Alas-diyes. Huminto sa tapat ng branch ang itim na SUV. 'Yung nakita mo noong Day 13.");
    showDialogue("Mika", "Papa.");
    showDialogue(player->name, "Papa? Mika, 'yung 'wrong branch' na SUV... ito pala 'yon.");
    showDialogue("Narrator", "Bumaba ang isang lalaking naka-barong, pilak na ang buhok. Yumuko nang bahagya si Sir Dante. Bihira mo 'yong makita.");
    ChangeBackground(&currentBg, IMG_BG_COUNTER); // Day 30 reveal: bg_branch_front -> counter -> sidewalk
    PlaySfxSafe(gameAudio.sfxStingReveal);
    showDialogue("Mr. Villareal", "Ramon Villareal. Ako ang may-ari ng buong food group na 'to. At ito si Mika Villareal Dizon. Anak ko.");
    showDialogue("Mika", "Dizon ang apelyido ni Mama. Hindi ko ginamit ang Villareal kasi, like... ayokong kilalanin ako dahil sa pera ng pamilya namin. Pamilya namin 'yon. Hindi ako.");
    showDialogue("Mr. Villareal", "Tatlumpung araw. Regular na crew, walang family money, walang apelyido. Pustahan namin. Sabi niya, kaya niya.");
    showDialogue(player->name, "Kaya pala ang mamahaling sapatos. Kaya pala labindalawang missed calls. Kaya pala ang 'spider'.");
    showDialogue("Mika", "Sorry. Hindi kita niloko. Pinrotektahan ko lang 'yung pagiging... ako.");
    showDialogue("Sir Dante", "Alam ko mula Day 2. Si Sir Ramon mismo ang nakiusap: tratuhin siya na parang kahit sino. Kaya mas mahigpit ako sa kanya. Hindi dahil galit ako. Dahil gusto kong makitang kaya niya.");

    if (player->repaidMika == 1)
    {
        showDialogue("Mr. Villareal", "Chineck ko ang lahat. Walang gastos na galing sa card ng pamilya. Pasado ka, anak.");
        showDialogue("Narrator", "Napasigaw nang mahina si Mika, tapos mabilis niyang tinakpan ang bibig niya. Natawa si Sir Dante. Halos hindi mo napansin, pero natawa siya.");
        showDialogue("Mr. Villareal", "At ikaw, iho. Ikaw ang crew na hindi nagtanong. May iniwan akong PHP 3,000 para sa'yo. Pasasalamat.");

        const char *giftOpts[] = {
            "\"Hindi po, sir. Hindi po ako tumulong para mabayaran.\"",
            "\"Sir, malaking tulong po 'to sa goal ko. Tatanggapin ko po.\" (+PHP 3000)"};
        int choice = showChoicePrompt("Mr. Villareal offers you PHP 3,000:", giftOpts, 2);

        if (choice == 1)
        {
            player->bossTrust += 2;
            player->mikaBond += 3;
            updateHappiness(player, 10);
            showDialogue("Mr. Villareal", "Sir Dante, tama ka. Genuine nga.");
            showDialogue("Sir Dante", "Sinabi ko na sa inyo.");
        }
        else
        {
            updateMoney(player, 3000);
            player->bossTrust -= 2;
            player->mikaBond -= 3;
            updateHappiness(player, -8);
            showDialogue("Mika", "Oh. Okay. Kailangan mo naman talaga ng pera. I get it.");
            showDialogue("Narrator", "Hindi nagsalita si Sir Dante. Tumingin lang siya sa'yo nang limang segundo. Parang limang taon.");
        }
    }
    else
    {
        showDialogue("Mr. Villareal", "Chineck ko rin ang mga transaction. May refund at remake na dumaan sa card ni Mika. Pera ng pamilya 'yon. Paglabag. Mika, uuwi ka na.");
        showDialogue("Mika", "Papa, please. Isang araw na lang.");

        char opt1[128];
        snprintf(opt1, sizeof(opt1), "\"Sir, ako po ang may kasalanan sa drawer. Babayaran ko po ang PHP %d.\"", player->drawerShort);
        const char *mikaStayOpts[3] = {
            opt1,
            "\"Sir, hindi po niya kasalanan. Mabait po siya sa amin.\"",
            "Tumahimik."};
        int choice = showChoicePrompt("Mr. Villareal wants Mika to leave. What do you do?", mikaStayOpts, 3);

        if (choice == 1)
        {
            loseMoney(player, player->drawerShort);
            player->repaidMika = 1;
            player->bossTrust += 2;
            player->mikaBond += 3;
            updateHappiness(player, 10);
            showDialogue("Mr. Villareal", "Isang taong nagbalik ng pera nang walang nag-uutos. Walang family money, kung ibinalik. Pasado ka, Mika.");
        }
        else if (choice == 2)
        {
            mikaStays = 0;
            player->mikaBond += 1;
            showDialogue("Mr. Villareal", "Maganda ang puso mo, iho. Pero hindi 'yon sagot sa patakaran.");
        }
        else
        {
            mikaStays = 0;
            player->mikaBond -= 3;
            updateHappiness(player, -8);
            showDialogue("Narrator", "Hindi ka nagsalita. Habang isinasakay si Mika sa SUV, hindi siya lumingon.");
        }
    }

    if (mikaStays == 1)
    {
        if (player->mikaBond >= 10)
        {
            showDialogue("Mika", "So, like, Mika Villareal Dizon. Pero ikaw, Mika lang. Dinner sa Sabado? Ako ang pipili ng lugar, ikaw ang pipili ng sasakyan. Split tayo. Promise, hindi kita ililibre sa mahal.");
            showDialogue(player->name, "Split? Sige. Basta fishball ang pampagana.");
        }
        else if (player->mikaBond >= 5)
        {
            showDialogue("Mika", "Friends muna tayo, ha? Pero seryoso, thank you. Hindi ko inakalang may makikilala akong totoong tao sa fast-food branch.");
        }
        else
        {
            showDialogue("Mika", "Thank you for the thirty days. Ingat ka, ha.");
        }
    }
    else
    {
        if (player->mikaBond >= 5)
            showDialogue("Narrator", "Gabi, nag-text si Mika: 'Hindi ako nakapagpaalam nang maayos. Babalik ako. Hintayin mo ako, ha?'");
        else
            showDialogue("Narrator", "Gabi, nag-text si Mika: 'Thanks for the thirty days.' Wala nang sumunod.");
    }

    ChangeBackground(&currentBg, IMG_BG_SIDEWALK);
    showDialogue("Narrator", "Paglabas mo ng branch, nakaupo si Jelo sa bangketa. Walang sunglasses. Walang porma. Pero nakangiti.");

    if (player->loanedToJelo > 0 && player->friendship >= 3)
    {
        updateMoney(player, player->loanedToJelo);
        snprintf(message, sizeof(message),
                 "Bro, ito na ang PHP %d. Nag-part-time na ako sa karinderya ng kapitbahay. Pinag-ipunan ko 'to.",
                 player->loanedToJelo);
        showDialogue("Jelo", message);
    }
    else if (player->loanedToJelo > 0)
    {
        showDialogue("Jelo", "Bro, wala pa 'yung hiniram ko. Hindi ko makakalimutan 'yon. Babayaran kita, kahit tumagal pa.");
    }
    else if (player->friendship >= 3)
    {
        showDialogue("Jelo", "Bro, salamat sa lahat. Hindi ako nangutang sa'yo ng pera, pero marami kang naitulong na hindi ko mababayaran.");
    }
    else
    {
        showDialogue("Jelo", "Bro... sorry ulit. Sana balang araw, maayos pa tayo.");
    }

    if (player->bossTrust >= 8)
        showDialogue("Sir Dante", "Hindi ko sasabihing proud ako. Pero kung may bakante bukas, ikaw ang una kong tatawagan.");
    else
        showDialogue("Sir Dante", "Matuto ka. Hindi lahat ng tama, nakikita ng iba. Pero nakikita ko.");

    showDialogue(player->name, "Tatlumpung araw. PHP 250 kada araw. Ang natutunan ko: ang pera, nauubos. Ang pagkatao, hindi, kung iingatan mo.");
    showDialogue("Narrator", "Tapos na ang 30-day challenge. Ito ang kinalabasan.");
}

// ============================================================================
// FINAL ENDING SCREEN
// ============================================================================
void showEnding(struct Player *player)
{
    ChangeBackground(&currentBg, IMG_BG_ENDING);
    int reachedGoal = (player->money >= SAVINGS_TARGET) ? 1 : 0;

    const char *endingTitle = "ENDING: SURVIVOR";
    const char *endingDesc = "You made it through 30 days. Next time, spend wiser, and love harder.";
    BgmId endingBgm = BGM_END_HOPEFUL;

    if (reachedGoal == 1 && player->happiness >= 50 && player->friendship >= 6 &&
        player->mikaBond >= 10 && player->bossTrust >= 8)
    {
        endingTitle = "ENDING: BUDGET BATTLE CHAMPION";
        endingDesc = "You hit your goal, kept your sanity, saved your friend, won the girl, and earned your boss's respect. Walang nawala sa'yo. Ito ang tunay na panalo.";
        endingBgm = BGM_END_TRIUMPH;
    }
    else if (reachedGoal == 1 && player->happiness >= 50)
    {
        endingTitle = "ENDING: WISE SAVER";
        endingDesc = "You hit your goal and stayed healthy. But you left some people behind.";
        endingBgm = BGM_END_TRIUMPH;
    }
    else if (reachedGoal == 1)
    {
        endingTitle = "ENDING: BURNED OUT";
        endingDesc = "You have the money, but you forgot to live.";
        endingBgm = BGM_END_TIRED;
    }
    else if (player->mikaBond >= 10)
    {
        endingTitle = "ENDING: PUSONG MAMON";
        endingDesc = "You missed the money goal, but you gained something money can't buy.";
        endingBgm = BGM_END_HOPEFUL;
    }
    else if (player->friendship >= 6)
    {
        endingTitle = "ENDING: LOYAL FRIEND";
        endingDesc = "You missed the goal, but Jelo will remember who stood by him.";
        endingBgm = BGM_END_HOPEFUL;
    }
    else if (player->bossTrust >= 8)
    {
        endingTitle = "ENDING: SIR DANTE'S PRIDE";
        endingDesc = "You missed the goal, but you earned the respect of a very strict man.";
        endingBgm = BGM_END_HOPEFUL;
    }

    PlayBgm(endingBgm);

    char summary[768];
    snprintf(summary, sizeof(summary),
             "Final Money: PHP %d / %d\nEnergy: %d/100 | Happiness: %d/100\nJelo Friendship: %d | Mika Bond: %d | Boss Trust: %d\n\n%s\n\nTry again and make different choices for a different ending!",
             player->money, SAVINGS_TARGET, player->energy, player->happiness,
             player->friendship, player->mikaBond, player->bossTrust, endingDesc);

    showNoticeScreen(endingTitle, summary, GOLD);
}