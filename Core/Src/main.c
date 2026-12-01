/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Simple Math Game
  ******************************************************************************
  * @attention
  *
  * This game presents the user with a math question. It is played over the serial interface.
  * The user can reset the game with the on-board reset button of the NUCLEO board.
  * Baud Rate = 115200
  *
  * Copyright (c) 2023 STMicroelectronics.
  * Copyright (c) 2023 Dr. Billy Kihei, for CPE 2200
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;
DMA_HandleTypeDef hdma_usart2_rx;
DMA_HandleTypeDef hdma_usart2_tx;

/* USER CODE BEGIN PV */

// Game States
typedef enum
{
    MAIN_MENU,
    INSTRUCTIONS,
    CHARACTER_CREATION,
	CLASS_SELECTION,
    DIFFICULTY_SELECT,
    EXPLORATION,
	SHIPWRECK,
	SHIPWRECK_PUZZLE,
	TEMPLE,
	TEMPLE_PUZZLE,
	TREASURE_CHAMBER,
	TREASURE_PUZZLE,
    INVENTORY,
    MAP,
    DIALOGUE,
    COMBAT,
    PUZZLE,
    GAME_OVER,
    VICTORY

} GameState;

// Game Variables
volatile GameState currentState = MAIN_MENU;

uint8_t screenDisplayed = 0;
uint8_t gameRunning = 1;

// Character Creation Variables
volatile uint8_t nameEntered = 0;
volatile uint8_t nameCaptured = 0;

uint8_t pirateName[20];
volatile uint8_t nameLength = 0;

//Pirate Class
uint8_t pirateClass = 0;
uint8_t difficulty = 0;

// Exploration Variables
uint8_t currentLocation = 0;
uint8_t shipwreckKey = 0;
uint8_t stoneTablet = 0;
GameState previousState = EXPLORATION;
/* USER CODE END PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_DMA_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
volatile uint8_t dataAvail = 0;
uint8_t rx_buff[1];
// Main Menu
uint8_t Welcome[] =
    "\r\n==============================\r\n"
    " PIRATE ADVENTURE: LOST TREASURE\r\n"
    "==============================\r\n"
    "1. Start Game\r\n"
    "2. Instructions\r\n"
    "3. Quit\r\n"
    "Select an option: ";

// Instructions
uint8_t Instructions[] =
    "\r\n===== GAME INSTRUCTIONS =====\r\n"
    "Explore an unexplored island.\r\n"
    "Collect items and solve puzzles.\r\n"
    "Defeat challenges to find treasure.\r\n"
    "\r\nPress B to return to menu: ";

// Character Creation
uint8_t Character[] =
    "\r\n===== CHARACTER CREATION =====\r\n"
    "Welcome aboard, Captain!\r\n"
    "Enter your pirate name (max 19 characters).\r\n"
    "Press ENTER when finished: ";
uint8_t NameGreeting[] = "\r\nAhoy, ";

uint8_t NameSaved[] =
    "! Your pirate name has been saved!\r\n"
    "Press B to return to the main menu: ";

// Pirate Class Selection
uint8_t ClassSelection[] =
    "\r\n===== CHOOSE YOUR PIRATE CLASS =====\r\n"
    "1. Warrior\r\n"
    "   Increased health and combat damage.\r\n"
    "2. Navigator\r\n"
    "   Better exploration and puzzle clues.\r\n"
    "\r\nSelect your class: ";

uint8_t ClassSaved[] =
    "\r\nYour pirate class has been selected!\r\n";

uint8_t NavigatorHint[] =
    "\r\n[NAVIGATOR ABILITY]\r\n"
    "Your knowledge reveals an ancient clue!\r\n"
    "The answer is something that repeats your voice.\r\n";
uint8_t WarriorAbility[] =
    "\r\n[WARRIOR ABILITY]\r\n"
    "Your strength helps you overcome the challenge!\r\n";

uint8_t DifficultySelection[] =
    "\r\n===== SELECT DIFFICULTY =====\r\n"
    "1. Easy\r\n"
    "   Fewer challenges and more hints.\r\n"
    "2. Hard\r\n"
    "   More difficult puzzles and combat.\r\n"
    "\r\nSelect difficulty: ";

// Combat Variables
uint8_t playerHealth = 0;
uint8_t maxPlayerHealth = 0;
uint8_t playerDamage = 0;

uint8_t enemyHealth = 0;
uint8_t enemyDamage = 0;

uint8_t healAmount = 0;
uint8_t isDefending = 0;
uint8_t combatStarted = 0;

uint8_t Exploration[] =
    "\r\n===== THE MYSTERIOUS ISLAND =====\r\n"
    "Ahoy, Captain! Your adventure begins.\r\n"
    "Your crew has discovered an island.\r\n"
    "\r\n"
    "1. Shipwreck Cove\r\n"
    "2. Ancient Temple\r\n"
    "3. View Map\r\n"
    "4. View Inventory\r\n"
	"5. Explore Treasure Chamber\r\n"
    "\r\nWhere would you like to explore? ";

uint8_t MapReturn[] =
    "\r\n"
    "B. Return to previous location\r\n"
    "\r\nEnter your choice: ";
uint8_t islandIntroShown = 0;

uint8_t ShipArt[] =
    "\r\n"
    "             |    |    |\r\n"
    "            )_)  )_)  )_)\r\n"
    "           )___))___))___)\\\r\n"
    "          )____)____)_____)\\\\\r\n"
    "        _____|____|____|____\\\\\\__\r\n"
    "---------\\                   /---------\r\n"
    "          \\_________________/\r\n"
    "\r\n";

uint8_t LocationMenu[] =
    "\r\n===== ISLAND EXPLORATION =====\r\n"
    "1. Shipwreck Cove\r\n"
    "2. Ancient Temple\r\n"
    "3. View Map\r\n"
    "4. View Inventory\r\n"
	"5. Explore Treasure Chamber\r\n"
    "\r\nWhere would you like to explore? ";

uint8_t KeyFoundStatus[] =
    "Hidden Key: FOUND\r\n";

uint8_t KeyMissingStatus[] =
    "Hidden Key: NOT FOUND\r\n";

uint8_t TabletFoundStatus[] =
    "Stone Tablet: FOUND\r\n";

uint8_t TabletMissingStatus[] =
    "Stone Tablet: NOT FOUND\r\n";

uint8_t InventoryReturn[] =
    "\r\nB. Return to previous location\r\n"
    "\r\nSelect an option: ";

uint8_t IslandMapTop[] =
    "\r\n"
    "             THE LOST ISLAND\r\n"
    "\r\n"
    "       ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~\r\n"
    "    ~          _____________          ~\r\n"
    "  ~          /               \\          ~\r\n"
    " ~          /   ^  ^  ^        \\         ~\r\n"
    " ~         |   ^ MOUNTAINS ^    |        ~\r\n"
    " ~         |      ^  ^          |        ~\r\n"
    " ~         |        S           |        ~\r\n"
    " ~         |   ANCIENT TEMPLE   |        ~\r\n";

uint8_t IslandMapForest[] =
	" ~         |                    |        ~\r\n"
	" ~         |                    |        ~\r\n"
	" ~         |  T T T T T T       |        ~\r\n"
	" ~         | T   FOREST   T     |        ~\r\n"
	" ~         |  T T T T T T       |        ~\r\n"
	" ~         |                    |        ~\r\n"
	" ~         |                    |        ~\r\n";

uint8_t IslandMapMiddle[] =
    " ~         |                    |        ~\r\n"
    " ~         |          K         |        ~\r\n"
    " ~         |   SHIPWRECK COVE   |        ~\r\n";
uint8_t IslandMapBottom[] =
    " ~         |      __/\\__        |        ~\r\n"
    " ~         |     / WRECK \\      |        ~\r\n"
    " ~         |                 /          ~\r\n"
    "  ~          \\_____BEACH_____/          ~\r\n"
    "       ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~ ~\r\n"
    "\r\n"
    "       ===== MAP LEGEND =====\r\n"
    "       X = YOUR LOCATION\r\n"
    "       K = HIDDEN KEY\r\n"
    "       S = STONE TABLET\r\n";

uint8_t IslandBoatArt[] =
    "\r\n"
    "                 |                 \r\n"
    "                /|\\                \r\n"
    "               / | \\               \r\n"
    "              /  |  \\              \r\n"
    "             /   |   \\             \r\n"
    "            /    |    \\            \r\n"
    "           /     |     \\           \r\n"
    "          /______|______\\           \r\n"
    "                 |                 \r\n"
    "          _______|_______          \r\n"
    "         /               \\         \r\n"
    "        /                 \\        \r\n"
    "       /___________________\\       \r\n"
    "       \\___________________/       \r\n"
    "          \\_____________/          \r\n"
    "       ~~~~~~~~~~~~~~~~~~~~~        \r\n"
    "    ~~~~~~~~~~~~~~~~~~~~~~~~~~~     \r\n"
    "\r\n";

//Inventory, Shipwreck, and Temple
uint8_t InventoryMenu[] =
    "\r\n===== PIRATE INVENTORY =====\r\n"
    "\r\n";

uint8_t Shipwreck[] =
    "\r\n===== SHIPWRECK COVE =====\r\n"
    "You discover an abandoned pirate ship.\r\n"
    "Something valuable may be hidden nearby.\r\n"
    "\r\n"
    "1. Search the ship\r\n"
    "2. View Map\r\n"
    "3. Return to island exploration\r\n"
    "\r\nSelect an option: ";

uint8_t Temple[] =
    "\r\n===== ANCIENT TEMPLE =====\r\n"
    "You discover an ancient stone temple.\r\n"
    "A mysterious puzzle guards its entrance.\r\n"
    "\r\n"
    "1. Approach the entrance\r\n"
    "2. View Map\r\n"
    "3. Return to island exploration\r\n"
    "\r\nSelect an option: ";

uint8_t ShipwreckPuzzle[] =
    "\r\n===== SHIPWRECK PUZZLE =====\r\n"
    "A message is carved into the ship:\r\n"
    "\r\n"
    "I have hands but cannot clap.\r\n"
    "I have a face but cannot smile.\r\n"
    "What am I?\r\n"
    "\r\n"
    "1. A clock\r\n"
    "2. A skeleton\r\n"
    "3. A compass\r\n"
    "\r\nEnter your answer: ";

uint8_t shipwreckAttempts = 0;
uint8_t templeAttempts = 0;
uint8_t treasureAttempts = 0;

uint8_t maxAttempts;


uint8_t KeyFound[] =
    "\r\nCorrect! You discovered the Hidden Key!\r\n";

uint8_t PuzzleWrong[] =
    "\r\nIncorrect! Try again.\r\n";
uint8_t ShipwreckHint[] =
    "\r\nHINT: Only time will tell.\r\n";

uint8_t TemplePuzzle[] =
    "\r\n===== ANCIENT TEMPLE PUZZLE =====\r\n"
    "An inscription appears on the stone wall:\r\n"
    "\r\n"
    "I speak without a mouth and hear without ears.\r\n"
    "I have no body, but come alive with the wind.\r\n"
    "What am I?\r\n"
    "\r\n"
    "1. An echo\r\n"
    "2. A shadow\r\n"
    "3. A ghost\r\n"
    "\r\nEnter your answer: ";

uint8_t TabletFound[] =
    "\r\nCorrect! The temple door opens!\r\n"
    "You discovered the Stone Tablet!\r\n";

uint8_t TempleHint[] =
    "\r\nHINT: Your voice can create one in a canyon.\r\n";

//Treasure Chamber
uint8_t TreasureChamber[] =
    "\r\n===== TREASURE CHAMBER =====\r\n"
    "You discover a hidden chamber beneath the island.\r\n"
    "An ancient chest rests in the center.\r\n"
    "\r\n"
    "1. Examine the treasure chest\r\n"
    "2. Return to island exploration\r\n"
    "\r\nSelect an option: ";

uint8_t TreasureLocked[] =
    "\r\nThe entrance is sealed!\r\n"
    "You need the Hidden Key and Stone Tablet.\r\n";

uint8_t TreasurePuzzle[] =
    "\r\n"
    "===== THE PIRATE KING'S TRIAL =====\r\n"
    "\r\n"
    "The Stone Tablet reveals an ancient message:\r\n"
    "\r\n"
    "\"I command no ship, yet sailors follow my lead.\r\n"
    "I never touch the earth, yet guide those at sea.\r\n"
    "I remain in the heavens while kingdoms rise and fall.\r\n"
    "Find me, and you shall never lose your way.\r\n"
    "\r\n"
    "What am I?\"\r\n"
    "\r\n"
    "1. A Lighthouse\r\n"
    "2. The Moon\r\n"
    "3. The Horizon\r\n"
    "4. The North Star\r\n"
    "\r\n"
    "Select your answer: ";

uint8_t TempleDoorArt[] =
    "\r\n"
    "                  ___________________________________\r\n"
    "                 /                                   \\\r\n"
    "                /        /\                     \\     \\\r\n"
    "               /________/_______________________\\_____\\\r\n"
    "               |   []      []       []      []        |\r\n"
    "               |                                       |\r\n"
    "               |       _______________________         |\r\n"
    "               |      |                       |        |\r\n"
    "               |      |    /\           /\    |        |\r\n"
    "               |      |   /  \\         /  \\   |        |\r\n"
    "               |      |  |    |       |    |  |        |\r\n"
    "               |      |  |    |  ___  |    |  |        |\r\n"
    "               |      |  |    | /   \\ |    |  |        |\r\n"
    "               |      |  |    | | O | |    |  |        |\r\n"
    "               |      |  |    | \\___/ |    |  |        |\r\n"
    "               |      |  |    |       |    |  |        |\r\n"
    "               |      |  |____|_______|____|  |        |\r\n"
    "               |      |                       |        |\r\n"
    "               |      |_______________________|        |\r\n"
    "               |                                       |\r\n"
    "               |   *   *   *   *   *   *   *   *       |\r\n"
    "               |_______________________________________|\r\n"
    "              /_________________________________________\\\r\n"
    "             /___________________________________________\\\r\n"
    "\r\n"
    "              THE ANCIENT TEMPLE OF THE LOST KING\r\n"
    "                  ONLY THE WORTHY MAY ENTER\r\n"
    "\r\n";

uint8_t TreasureHint[] =
    "\r\nHINT: Think of the star that points sailors north.\r\n";

uint8_t VictoryArt[] =
    "\r\n"
    "********************************************************************************\r\n"
    "              |                 |                 |\r\n"
    "              |              .=\"\";=.              |\r\n"
    "   ___________|_______________________________|_______________________________\r\n"
    "  |                              ,-\"\",=\"\"\"       `\"=.                           |\r\n"
    "  |_____________________________\"=._o`\"-.          `\"=.________________________\r\n"
    "              |                     `\"=._o`\"=.          |\r\n"
    "   ___________|_____________________________.=._o\"=._._.-=\"\"\"\"=.________________\r\n"
    "  |                            .--\"\"  ,;  `\"=.o.\" , -\" \"\"\"-.                     |\r\n"
    "  |___________________________|__.-\"\"  `,`,;` `\"=._o.\" , -\" \"\"\"-.________________\r\n"
    "              |             |o\"=. _,`  ` ; `,;` `\"=._.-.; ;     |\r\n"
    "   ___________|_____________|;`-.o\"=._; .\"  ; ;` `\"=._.-.; ;____________________\r\n"
    "  |                          |o;    (#) `-.o \"=._._--\"_o.-; ;                  |\r\n"
    "  |__________________________|;       \"       `\"o|o_.--\"    ;o;_________________\r\n"
    " ___/______/______/_____|o;._                         ;o;____/______/______/____\r\n"
    "/______/______/______/____\"=.o--._             ;|;        ;;/______/______/______/\r\n"
    "     /______/______/______/___\"=._o--._       ;o|o;    _.-;o;______/______/______/\r\n"
    " /______/______/______/____/____\"=._o._;|;_.--\"o.-\"____/______/______/______/____\r\n"
    "    /______/______/______/______/____\"=.o|o_.--\"____/______/______/______/______\r\n"
    " /______/______/______/______/______/____/______/______/______/______/______/____/\r\n"
    "********************************************************************************\r\n"
    "\r\n"
    "          CONGRATULATIONS, CAPTAIN!\r\n"
    "          YOU HAVE FOUND THE LOST TREASURE!\r\n"
    "\r\n";

// Invalid Selection
uint8_t Invalid[] =
    "\r\nInvalid selection. Try again.\r\n";

//Game Over
uint8_t gameOverReason = 0;
uint8_t ShipwreckGameOver[] =
    "\r\n"
    "THE SHIP HAS COLLAPSED!\r\n"
    "The wreckage swallowed your crew.\r\n"
    "Your adventure ends at Shipwreck Cove.\r\n";

uint8_t CombatGameOver[] =
    "\r\nTHE ENEMY PIRATE HAS DEFEATED YOU!\r\n"
    "Your strength was not enough to overcome him.\r\n"
    "The Hidden Key remains lost in the shipwreck.\r\n";

uint8_t TempleGameOver[] =
    "\r\n"
    "THE TEMPLE DOORS HAVE SEALED!\r\n"
    "You are trapped inside the ancient temple.\r\n"
    "The secrets will remain undiscovered.\r\n";

uint8_t TreasureGameOver[] =
    "\r\n"
    "THE TREASURE CHAMBER IS COLLAPSING!\r\n"
    "The treasure is lost beneath the ruins.\r\n"
    "You waited too long, Captain!\r\n";

uint8_t GameOverTitle[] =
    "\r\n"
    "========================================\r\n"
    "              GAME OVER                 \r\n"
    "========================================\r\n"
    "\r\n";

uint8_t GameOver[] =
    "\r\n"
    "========================================\r\n"
    "              GAME OVER                 \r\n"
    "========================================\r\n"
    "\r\n"
    "          YOUR ADVENTURE ENDS HERE!\r\n"
    "\r\n"
    "The challenge proved too difficult.\r\n"
    "Your crew has been lost, and the treasure\r\n"
    "will remain hidden for another day.\r\n"
    "\r\n"
    "          BETTER LUCK NEXT TIME, CAPTAIN!\r\n"
    "\r\n"
	    "Press M to return to the Main Menu.\r\n";;

// Goodbye
uint8_t Goodbye[] =
    "\r\nLeaving the game, Captain!\r\n";

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_DMA_Init();
  /* USER CODE BEGIN 2 */
  HAL_UART_Receive_IT(&huart2, rx_buff, 1);
  /* USER CODE END 2 */

  /* Game engine runs in infinite loop until finished. */
  /* Game engine BEGIN WHILE */
  /* Pirate Adventure Game Loop */

  while(gameRunning)
  {
      // Display the screen only once
      if(screenDisplayed == 0)
      {
          switch(currentState)
          {
              case MAIN_MENU:
                  HAL_UART_Transmit(&huart2, Welcome,
                          sizeof(Welcome)-1, HAL_MAX_DELAY);
                  break;

              case INSTRUCTIONS:
                  HAL_UART_Transmit(&huart2, Instructions,
                          sizeof(Instructions)-1, HAL_MAX_DELAY);
                  break;

              case CHARACTER_CREATION:
                  HAL_UART_Transmit(&huart2, Character,
                          sizeof(Character)-1, HAL_MAX_DELAY);
                  break;

              case CLASS_SELECTION:
                  HAL_UART_Transmit(&huart2, ClassSelection,
                          sizeof(ClassSelection)-1, HAL_MAX_DELAY);
                  break;

              case DIFFICULTY_SELECT:
                  HAL_UART_Transmit(&huart2, DifficultySelection,
                          sizeof(DifficultySelection)-1, HAL_MAX_DELAY);
                  break;

              case EXPLORATION:

                  if(islandIntroShown == 0)
                  {
                      // Display pirate ship ASCII art
                      HAL_UART_Transmit(&huart2, ShipArt,
                              sizeof(ShipArt)-1, HAL_MAX_DELAY);

                      // Display island introduction
                      HAL_UART_Transmit(&huart2, Exploration,
                              sizeof(Exploration)-1, HAL_MAX_DELAY);

                      islandIntroShown = 1;
                  }
                  else
                  {
                      // Display island location menu
                      HAL_UART_Transmit(&huart2, LocationMenu,
                              sizeof(LocationMenu)-1, HAL_MAX_DELAY);
                  }

                  break;

              case INVENTORY:

                  HAL_UART_Transmit(&huart2, InventoryMenu,
                                    sizeof(InventoryMenu)-1, HAL_MAX_DELAY);

                  if(shipwreckKey == 1)
                  {
                      HAL_UART_Transmit(&huart2, KeyFoundStatus,
                                        sizeof(KeyFoundStatus)-1, HAL_MAX_DELAY);
                  }
                  else
                  {
                      HAL_UART_Transmit(&huart2, KeyMissingStatus,
                                        sizeof(KeyMissingStatus)-1, HAL_MAX_DELAY);
                  }

                  if(stoneTablet == 1)
                  {
                      HAL_UART_Transmit(&huart2, TabletFoundStatus,
                                        sizeof(TabletFoundStatus)-1, HAL_MAX_DELAY);
                  }
                  else
                  {
                      HAL_UART_Transmit(&huart2, TabletMissingStatus,
                                        sizeof(TabletMissingStatus)-1, HAL_MAX_DELAY);
                  }

                  HAL_UART_Transmit(&huart2, InventoryReturn,
                                    sizeof(InventoryReturn)-1, HAL_MAX_DELAY);

                  break;

              case MAP:

            	  HAL_UART_Transmit(&huart2, IslandMapTop, sizeof(IslandMapTop)-1, HAL_MAX_DELAY);

            	  if(currentLocation == 2) {
            	      uint8_t TabletMarker[] = " ~         |      X S         |        ~\r\n";
            	      HAL_UART_Transmit(&huart2, TabletMarker, sizeof(TabletMarker)-1, HAL_MAX_DELAY);
            	  }
            	  else
            	  {
            	      uint8_t NoTempleX[] = " ~         |                    |        ~\r\n";
            	      HAL_UART_Transmit(&huart2, NoTempleX, sizeof(NoTempleX)-1, HAL_MAX_DELAY);
            	  }

            	  HAL_UART_Transmit(&huart2, IslandMapForest, sizeof(IslandMapForest)-1, HAL_MAX_DELAY);

            	  if(currentLocation == 1) {
            	      uint8_t ShipwreckX[] = " ~         |       X K          |        ~\r\n";
            	      HAL_UART_Transmit(&huart2, ShipwreckX, sizeof(ShipwreckX)-1, HAL_MAX_DELAY);
                  }
                  else
                  {
                      uint8_t NoShipwreckX[] = " ~         |                    |        ~\r\n";
                      HAL_UART_Transmit(&huart2, NoShipwreckX, sizeof(NoShipwreckX)-1, HAL_MAX_DELAY);
                  }

                  HAL_UART_Transmit(&huart2, IslandMapBottom, sizeof(IslandMapBottom)-1, HAL_MAX_DELAY);

                  break;

              case SHIPWRECK:
                  HAL_UART_Transmit(&huart2, IslandBoatArt,
                          sizeof(IslandBoatArt)-1, HAL_MAX_DELAY);

                  HAL_UART_Transmit(&huart2, Shipwreck,
                          sizeof(Shipwreck)-1, HAL_MAX_DELAY);
                  break;

              case COMBAT:
              {
                  char combatMessage[250];

                  sprintf(combatMessage,
                          "\r\n===== SHIPWRECK COMBAT =====\r\n"
                          "As you search the abandoned ship, another pirate\r\n"
                          "suddenly emerges from the wreckage!\r\n"
                          "\"You shouldn't be here! Prepare to fight!\"\r\n"
                          "\r\n"
                          "Your Health: %d\r\n"
                          "Enemy Health: %d\r\n"
                          "\r\n"
                          "1. Attack\r\n"
                          "2. Defend\r\n"
                          "3. Heal\r\n"
                          "\r\nSelect an action: ",
                          playerHealth, enemyHealth);

                  HAL_UART_Transmit(&huart2, (uint8_t*)combatMessage,
                          strlen(combatMessage), HAL_MAX_DELAY);
                  break;
              }

              case TEMPLE:
                  HAL_UART_Transmit(&huart2, TempleDoorArt,
                                    sizeof(TempleDoorArt)-1, HAL_MAX_DELAY);

                  HAL_UART_Transmit(&huart2, Temple,
                                    sizeof(Temple)-1, HAL_MAX_DELAY);
                  break;

              case SHIPWRECK_PUZZLE:

                  if(pirateClass == 1)
                  {
                      HAL_UART_Transmit(&huart2, WarriorAbility,
                                        sizeof(WarriorAbility)-1, HAL_MAX_DELAY);
                  }

                  HAL_UART_Transmit(&huart2, ShipwreckPuzzle,
                                    sizeof(ShipwreckPuzzle)-1, HAL_MAX_DELAY);

                  break;

              case TEMPLE_PUZZLE:
            	  if(pirateClass == 2)
            	  {
            	      HAL_UART_Transmit(&huart2, NavigatorHint,
            	                        sizeof(NavigatorHint)-1, HAL_MAX_DELAY);
            	  }
                  HAL_UART_Transmit(&huart2, TemplePuzzle,
                          sizeof(TemplePuzzle)-1, HAL_MAX_DELAY);
                  break;

              case TREASURE_CHAMBER:

                  HAL_UART_Transmit(&huart2, TreasureChamber,
                                    sizeof(TreasureChamber)-1, HAL_MAX_DELAY);

                  break;

              case TREASURE_PUZZLE:

                  if(pirateClass == 2)
                  {
                      uint8_t FinalNavigatorHint[] =
                          "\r\n[NAVIGATOR ABILITY]\r\n"
                          "Look for the fixed star sailors use to find north.\r\n";

                      HAL_UART_Transmit(&huart2, FinalNavigatorHint,
                                        sizeof(FinalNavigatorHint)-1, HAL_MAX_DELAY);
                  }

                  HAL_UART_Transmit(&huart2, TreasurePuzzle,
                                    sizeof(TreasurePuzzle)-1, HAL_MAX_DELAY);

                  break;

              case GAME_OVER:
            	  HAL_UART_Transmit(&huart2, GameOverTitle,
            	                    sizeof(GameOverTitle)-1, HAL_MAX_DELAY);

                  if(gameOverReason == 1)
                  {
                      HAL_UART_Transmit(&huart2, ShipwreckGameOver,
                                        sizeof(ShipwreckGameOver)-1, HAL_MAX_DELAY);
                  }
                  else if(gameOverReason == 2)
                  {
                      HAL_UART_Transmit(&huart2, TempleGameOver,
                                        sizeof(TempleGameOver)-1, HAL_MAX_DELAY);
                  }
                  else if(gameOverReason == 3)
                  {
                      HAL_UART_Transmit(&huart2, TreasureGameOver,
                                        sizeof(TreasureGameOver)-1, HAL_MAX_DELAY);
                  }
                  else if(gameOverReason == 4)
                  {
                      HAL_UART_Transmit(&huart2, CombatGameOver,
                              sizeof(CombatGameOver)-1, HAL_MAX_DELAY);
                  }
                  else
                  {
                      HAL_UART_Transmit(&huart2, GameOver,
                                        sizeof(GameOver)-1, HAL_MAX_DELAY);
                  }
                  uint8_t RestartMessage[] =
                      "\r\nPress M to return to the Main Menu.\r\n";

                  HAL_UART_Transmit(&huart2, RestartMessage,
                          sizeof(RestartMessage)-1, HAL_MAX_DELAY);

                  break;

              case VICTORY:

                  HAL_UART_Transmit(&huart2, VictoryArt,
                                    sizeof(VictoryArt)-1, HAL_MAX_DELAY);

                  break;
          }

          screenDisplayed = 1;
      }

      // Check for keyboard input
      if(dataAvail == 1)
      {
          dataAvail = 0;

          switch(currentState)
          {
              case MAIN_MENU:

            	  if(rx_buff[0] == '1')
            	  {
            	      nameLength = 0;
            	      nameEntered = 0;
            	      nameCaptured = 0;

            	      currentState = CHARACTER_CREATION;
            	  }
                  else if(rx_buff[0] == '2')
                  {
                      currentState = INSTRUCTIONS;
                  }
                  else if(rx_buff[0] == '3')
                  {
                      HAL_UART_Transmit(&huart2, Goodbye,
                              sizeof(Goodbye)-1, HAL_MAX_DELAY);

                      gameRunning = 0;
                  }
                  else
                  {
                      HAL_UART_Transmit(&huart2, Invalid,
                              sizeof(Invalid)-1, HAL_MAX_DELAY);
                  }
                  break;

              case INSTRUCTIONS:

                  if(rx_buff[0] == 'b' || rx_buff[0] == 'B')
                  {
                      currentState = MAIN_MENU;
                  }
                  break;

              case CHARACTER_CREATION:

                  if(nameCaptured == 1 &&
                     (rx_buff[0] == 'b' || rx_buff[0] == 'B'))
                  {
                      nameCaptured = 0;
                      nameLength = 0;

                      currentState = MAIN_MENU;
                  }
                  break;

              case CLASS_SELECTION:

                  if(rx_buff[0] == '1')
                  {
                      pirateClass = 1;  // Warrior
                      currentState = DIFFICULTY_SELECT;
                  }
                  else if(rx_buff[0] == '2')
                  {
                      pirateClass = 2;  // Navigator
                      currentState = DIFFICULTY_SELECT;
                  }
                  else
                  {
                      HAL_UART_Transmit(&huart2, Invalid,
                              sizeof(Invalid)-1, HAL_MAX_DELAY);
                  }
                  break;

              case DIFFICULTY_SELECT:

            	  if(rx_buff[0] == '1')
            	  {
            	      difficulty = 1;

            	      if(pirateClass == 1)  // Warrior
            	      {
            	          maxPlayerHealth = 120;
            	          playerDamage = 25;
            	      }
            	      else  // Navigator
            	      {
            	          maxPlayerHealth = 80;
            	          playerDamage = 15;
            	      }

            	      playerHealth = maxPlayerHealth;

            	      enemyHealth = 30;
            	      enemyDamage = 10;
            	      healAmount = 20;

            	      maxAttempts = 3;
            	      currentState = EXPLORATION;
            	  }
            	  else if(rx_buff[0] == '2')
            	  {
            	      difficulty = 2;

            	      if(pirateClass == 1)  // Warrior
            	      {
            	          maxPlayerHealth = 120;
            	          playerDamage = 25;
            	      }
            	      else  // Navigator
            	      {
            	          maxPlayerHealth = 80;
            	          playerDamage = 15;
            	      }

            	      playerHealth = maxPlayerHealth;

            	      enemyHealth = 50;
            	      enemyDamage = 20;
            	      healAmount = 10;

            	      maxAttempts = 2;
            	      currentState = EXPLORATION;
            	  }
                  else
                  {
                      HAL_UART_Transmit(&huart2, Invalid,
                                        sizeof(Invalid)-1, HAL_MAX_DELAY);
                  }

                  break;

              case EXPLORATION:

                  if(rx_buff[0] == '1')
                  {
                      currentLocation = 1;
                      currentState = SHIPWRECK;
                  }
                  else if(rx_buff[0] == '2')
                  {
                      currentLocation = 2;
                      currentState = TEMPLE;
                  }
                  else if(rx_buff[0] == '3')
                  {
                      previousState = currentState;
                      currentState = MAP;
                  }
                  else if(rx_buff[0] == '4')
                  {
                      previousState = EXPLORATION;
                      currentState = INVENTORY;
                  }
                  else if(rx_buff[0] == '5')
                  {
                      if(shipwreckKey == 1 && stoneTablet == 1)
                      {
                          currentLocation = 3;
                          currentState = TREASURE_CHAMBER;
                      }
                      else
                      {
                          HAL_UART_Transmit(&huart2, TreasureLocked,
                                            sizeof(TreasureLocked)-1, HAL_MAX_DELAY);
                      }
                  }
                  else
                  {
                      HAL_UART_Transmit(&huart2, Invalid,
                              sizeof(Invalid)-1, HAL_MAX_DELAY);
                  }
                  break;

              case INVENTORY:

                  if(rx_buff[0] == 'b' || rx_buff[0] == 'B')
                  {
                      currentState = previousState;
                  }

                  break;

              case MAP:

                  if(rx_buff[0] == 'b' || rx_buff[0] == 'B')
                  {
                      currentState = previousState;
                  }
                  else
                  {
                      HAL_UART_Transmit(&huart2, MapReturn, sizeof(MapReturn)-1, HAL_MAX_DELAY);
                  }

                  break;

              case SHIPWRECK:

            	  if(rx_buff[0] == '1')
            	  {
            	      combatStarted = 0;
            	      currentState = COMBAT;
            	  }
                  else if(rx_buff[0] == '2')
                  {
                      previousState = SHIPWRECK;
                      currentState = MAP;
                  }
                  else if(rx_buff[0] == '3')
                  {
                      currentLocation = 0;
                      currentState = EXPLORATION;
                  }

                  break;

              case COMBAT:

            	  if(rx_buff[0] == '1')  // Attack
            	  {
            	      if(playerDamage >= enemyHealth)
            	      {
            	          enemyHealth = 0;
            	          shipwreckKey = 1;
            	          combatStarted = 0;

            	          uint8_t CombatVictory[] =
            	              "\r\nYou defeated the enemy pirate!\r\n"
            	              "You search the shipwreck and discover the Hidden Key!\r\n";

            	          HAL_UART_Transmit(&huart2, CombatVictory,
            	                  sizeof(CombatVictory)-1, HAL_MAX_DELAY);

            	          currentState = SHIPWRECK;
            	      }
            	      else
            	      {
            	          enemyHealth -= playerDamage;
            	      }
            	  }
                  else if(rx_buff[0] == '2')  // Defend
                  {
                      isDefending = 1;
                  }
                  else if(rx_buff[0] == '3')  // Heal
                  {
                      playerHealth += healAmount;

                      if(playerHealth > maxPlayerHealth)
                      {
                          playerHealth = maxPlayerHealth;
                      }
                  }

                  // Enemy attacks if still alive
                  if(enemyHealth > 0)
                  {
                      uint8_t damageTaken = enemyDamage;

                      if(isDefending == 1)
                      {
                          damageTaken /= 2;
                          isDefending = 0;
                      }

                      if(damageTaken >= playerHealth)
                      {
                          playerHealth = 0;
                          gameOverReason = 4;
                          currentState = GAME_OVER;
                      }
                      else
                      {
                          playerHealth -= damageTaken;
                      }
                  }

                  break;

              case SHIPWRECK_PUZZLE:

                  if(rx_buff[0] == '1')
                  {
                      shipwreckKey = 1;
                      shipwreckAttempts = 0;

                      HAL_UART_Transmit(&huart2, KeyFound,
                                        sizeof(KeyFound)-1, HAL_MAX_DELAY);

                      currentState = SHIPWRECK;
                  }
                  else
                  {
                      shipwreckAttempts++;

                      HAL_UART_Transmit(&huart2, PuzzleWrong,
                                        sizeof(PuzzleWrong)-1, HAL_MAX_DELAY);

                      if(shipwreckAttempts >= maxAttempts)
                      {
                          gameOverReason = 1;
                          currentState = GAME_OVER;
                      }
                      else if(difficulty == 1)
                      {
                          HAL_UART_Transmit(&huart2, ShipwreckHint,
                                            sizeof(ShipwreckHint)-1, HAL_MAX_DELAY);
                      }
                  }

                  break;

              case TEMPLE:

            	  if(rx_buff[0] == '1')
            	  {
            	      templeAttempts = 0;
            	      currentState = TEMPLE_PUZZLE;
            	  }
                  else if(rx_buff[0] == '2')
                  {
                      previousState = TEMPLE;
                      currentState = MAP;
                  }
                  else if(rx_buff[0] == '3')
                  {
                      currentLocation = 0;
                      currentState = EXPLORATION;
                  }

                  break;

              case TEMPLE_PUZZLE:

                  if(rx_buff[0] == '1')
                  {
                      stoneTablet = 1;

                      HAL_UART_Transmit(&huart2, TabletFound,
                                        sizeof(TabletFound)-1, HAL_MAX_DELAY);

                      currentState = TEMPLE;
                  }
                  else
                  {
                      templeAttempts++;

                      HAL_UART_Transmit(&huart2, PuzzleWrong,
                                        sizeof(PuzzleWrong)-1, HAL_MAX_DELAY);

                      if(templeAttempts >= maxAttempts)
                      {
                          gameOverReason = 2;
                          currentState = GAME_OVER;
                      }
                      else if(difficulty == 1)
                      {
                          HAL_UART_Transmit(&huart2, TempleHint,
                                            sizeof(TempleHint)-1, HAL_MAX_DELAY);
                      }
                  }

                  break;

              case TREASURE_CHAMBER:

            	  if(rx_buff[0] == '1')
            	  {
            	      treasureAttempts = 0;
            	      currentState = TREASURE_PUZZLE;
            	  }
                  else if(rx_buff[0] == '2')
                  {
                      currentLocation = 0;
                      currentState = EXPLORATION;
                  }

                  break;

              case TREASURE_PUZZLE:

                  if(rx_buff[0] == '4')
                  {
                      if(shipwreckKey == 1 && stoneTablet == 1)
                      {
                          currentState = VICTORY;
                      }
                  }
                  else
                  {
                      treasureAttempts++;

                      HAL_UART_Transmit(&huart2, PuzzleWrong,
                                        sizeof(PuzzleWrong)-1, HAL_MAX_DELAY);

                      if(treasureAttempts >= maxAttempts)
                      {
                          gameOverReason = 3;
                          currentState = GAME_OVER;
                      }
                      else if(difficulty == 1)
                      {
                          HAL_UART_Transmit(&huart2, TreasureHint,
                                            sizeof(TreasureHint)-1, HAL_MAX_DELAY);
                      }
                  }

                  break;

              case GAME_OVER:

                  if(rx_buff[0] == 'm' || rx_buff[0] == 'M')
                  {
                      // Reset game progress
                      shipwreckKey = 0;
                      stoneTablet = 0;

                      playerHealth = 0;
                      enemyHealth = 0;

                      pirateClass = 0;
                      difficulty = 0;

                      currentLocation = 0;
                      gameOverReason = 0;

                      nameLength = 0;
                      nameEntered = 0;
                      nameCaptured = 0;

                      currentState = MAIN_MENU;
                  }

                  break;

              default:
                  currentState = MAIN_MENU;
                  break;
          }

          screenDisplayed = 0;
      }
          // Check if player finished entering their name
          if(nameEntered == 1)
          {
              nameEntered = 0;
              nameCaptured = 1;

              HAL_UART_Transmit(&huart2, NameGreeting,
                      sizeof(NameGreeting)-1, HAL_MAX_DELAY);

              HAL_UART_Transmit(&huart2, pirateName,
                      nameLength, HAL_MAX_DELAY);

              HAL_UART_Transmit(&huart2, NameSaved,
                      sizeof(NameSaved)-1, HAL_MAX_DELAY);

              currentState = CLASS_SELECTION;
              screenDisplayed = 0;
          }

  }

  } /* Game engine END WHILE */

  // Game over



/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel6_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel6_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel6_IRQn);
  /* DMA1_Channel7_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel7_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel7_IRQn);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */
/* If UART2 has received a byte from the user terminal this function
 * will be called.
 * dataAvail is used to indicate that the rx_buff has received new data and can be checked.
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART2)
    {
        uint8_t received = rx_buff[0];

        if(currentState == CHARACTER_CREATION && nameCaptured == 0)
        {
            if(received == '\r' || received == '\n')
            {
                if(nameLength > 0)
                {
                    pirateName[nameLength] = '\0';
                    nameEntered = 1;
                }
            }
            else if(received == 8 || received == 127)
            {
                if(nameLength > 0)
                {
                    nameLength--;
                }
            }
            else if(received >= 32 && received <= 126)
            {
                if(nameLength < sizeof(pirateName)-1)
                {
                    pirateName[nameLength] = received;
                    nameLength++;
                }
            }
        }
        else
        {
            dataAvail = 1;
        }

        HAL_UART_Receive_IT(&huart2, rx_buff, 1);
    }
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

