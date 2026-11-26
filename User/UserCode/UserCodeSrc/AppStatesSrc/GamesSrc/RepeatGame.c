#include <stdint.h>

#include "ButtonsDriver.h"
#include "BuzzersDriver.h"
#include "GameCompletedWidget.h"
#include "GameGenerationCommon.h"
#include "GameOverWidget.h"
#include "Lcd1602Driver.h"
#include "LedsDriver.h"
#include "LedsEffects.h"
#include "LevelCompleteWidget.h"
#include "RepeatGame.h"
#include "RepeatLevelGeneration.h"
#include "ResumeGame.h"
#include "SyncPeriphery.h"

#define MIN_GAME_LEVEL                      1       //!< Минимальный уровень игры
#define LED_ON_PERIOD_IN_MS                 500     //!< Время, на которое включается светодиод для индикации последовательности, мс
#define LEDS_OFF_PERIOD_IN_MS               500     //!< Время между включением светодиодов в последовательности, мс
#define ELEMENT_OF_SEQUENCE_PERIOD_IN_MS    (LED_ON_PERIOD_IN_MS + LEDS_OFF_PERIOD_IN_MS)   //!< Общее время отображения элемента игровой последовательности, мс
#define START_COUNTDOWN_VALUE_IN_SEC        3       //!< Стартовое значение для обратного отсчета при возвращении в игру, с
#define MS_INTERVAL_IN_SEC_QUANTITY         1000    //!< Количество мс в одной секунде
#define START_COUNTDOWN_VALUE_IN_MS         (START_COUNTDOWN_VALUE_IN_SEC * MS_INTERVAL_IN_SEC_QUANTITY)    //!< Стартовое значение для обратного отсчета при возвращении в игру, мс
#define LEVEL_COMPLETE_DELAY_MS             1500    //!< Задержка перед автоматическим переходом на следующий уровень, мс
#define RESUME_COUNTDOWN_STEP_MS            1000    //!< Шаг обратного отсчета при возобновлении игры, мс
#define RESUME_COUNTDOWN_TWO_SECONDS_MS     2000    //!< Порог для смены статуса обратного отсчета на "две секунды", мс
#define RESUME_COUNTDOWN_ONE_SECOND_MS      1000    //!< Порог для смены статуса обратного отсчета на "одну секунду", мс

//! \brief Параметры эффекта проигрыша
#define GAME_OVER_EFFECT_PERIOD_MS          800u    //!< Период мигания при проигрыше, мс
#define GAME_OVER_EFFECT_COUNT              3u      //!< Количество вспышек при проигрыше

//! \brief Количество нот в мелодии проигрыша
#define GAME_OVER_MELODY_COUNT      (sizeof(gameOverMelody) / sizeof(gameOverMelody[0]))

//! \brief Количество нот в мелодии победы
#define GAME_COMPLETED_MELODY_COUNT (sizeof(gameCompletedMelody) / sizeof(gameCompletedMelody[0]))

//! \brief Подсостояния фазы показа последовательности
typedef enum
{
    SHOW_ELEMENT_LED_ON = 0,    //!< Светодиод и звук включены
    SHOW_ELEMENT_LED_OFF        //!< Светодиод и звук выключены (пауза между элементами)
} ShowSequenceSubPhase;

//! \brief Состояния игры
typedef enum
{
    PHASE_SHOW_SEQUENCE = 0,        //!< Отображение игровой последовательности (игра запущена)
    PHASE_ENTER_SEQUENCE,           //!< Ввод игровой последовательности игроком (игра запущена)
    PHASE_GAME_RESUME,              //!< Возобновление игры
    PHASE_GAME_LEVEL_COMPLETED,     //!< Переход к следующему уровню
    PHASE_GAME_OVER,                //!< Игра проиграна
    PHASE_GAME_COMPLETED            //!< Пройдены все уровни в игре
} GamePhase;

//! \brief Структура контекста игры
//!        (для возвращения к игре после паузы)
typedef struct
{
    GamePhase currentGamePhase;             //!< Текущая фаза игры
    int16_t timerRemainingMs;               //!< Оставшееся время таймера
    uint8_t currentGameLevel;               //!< Номер текущего уровня
    uint8_t showElementOfSequenceIndex;     //!< Текущий элемент игровой последовательности при показе
    uint8_t enterElementsOfSequenceCounter; //!< Количество введенных элементов последовательности
    uint8_t lastEnterElementOfSequence;     //!< Значение последнего введенного элемента последовательности
    uint8_t isTimerActive;                  //!< Флаг активности таймера
    uint8_t showSequenceSubPhase;           //!< Подсостояние фазы показа последовательности
    uint8_t pendingPhaseAfterEnter;         //!< Фаза, в которую перейти после гашения последнего нажатия
} GameContext;

//! \brief Ноты, используемые при
//!        отображении последовательностей
typedef enum
{
    NOTE_C5,        //!< Нота C5 (до второй октавы)
    NOTE_D5,        //!< Нота D5 (ре второй октавы)
    NOTE_E5,        //!< Нота E5 (ми второй октавы)
    NOTE_F5,        //!< Нота F5 (фа второй октавы)
    NOTE_G5,        //!< Нота G5 (соль второй октавы)
    NOTE_A5,        //!< Нота A5 (ля второй октавы)
    NOTE_B5         //!< Нота B5 (си второй октавы)
} GameNotes;

//! \brief Частоты нот, которые используются
//!        при отображении последовательностей
static const uint16_t notesFrequencies[LEDS_QUANTITY] =
{
    523u,           //!< Нота C5
    587u,           //!< Нота D5
    659u,           //!< Нота E5
    698u,           //!< Нота F5
    784u,           //!< Нота G5
    880u,           //!< Нота A5
    988u            //!< Нота B5
};

//! \brief Параметры для установки цветов
static const LedState ledsColors[LEDS_QUANTITY] =
{
    { .green = 0,   .red = 0,   .blue = 255 },  //!< Синий цвет
    { .green = 0,   .red = 255, .blue = 0   },  //!< Красный цвет
    { .green = 128, .red = 0,   .blue = 0   },  //!< Зеленый цвет
    { .green = 0,   .red = 255, .blue = 255 },  //!< Пурпурный цвет
    { .green = 75,  .red = 150, .blue = 0   },  //!< Коричневый цвет
    { .green = 255, .red = 255, .blue = 255 },  //!< Белый цвет
    { .green = 255, .red = 255, .blue = 0   }   //!< Желтый цвет
};

//! \brief Мелодия проигрыша (нисходящая)
static const BuzzerNote gameOverMelody[] =
{
    { 392u, 200u },   //!< Нота G4
    { 349u, 200u },   //!< Нота F4
    { 311u, 200u },   //!< Нота D#4
    { 262u, 400u }    //!< Нота C4 (длинная)
};

//! \brief Мелодия победы (восходящая фанфара)
static const BuzzerNote gameCompletedMelody[] =
{
    { 523u,  150u },  //!< Нота C5
    { 659u,  150u },  //!< Нота E5
    { 784u,  150u },  //!< Нота G5
    { 1047u, 300u },  //!< Нота C6 (длинная)
    { 784u,  150u },  //!< Нота G5
    { 1047u, 400u }   //!< Нота C6 (длинная)
};

//! Строки для вывода на экран в ходе игры
static const char *gameText[] =
{
    "   СЛЕДИ",
    "  ПОВТОРИ РЯД"
};

static GameContext gameSaveContext = { 0 };                     //!< Игровой контекст для сохранения состояния игры
static Buzzer buzzer = BUZZER_LARGE;                            //!< Зуммер для воспроизведения нот
static CoundownStatus coundownStatus = COUNTDOWN_THREE_SECONDS; //!< Статус обратного отсчета при возобновлении игры
static GamePhase gamePhase = PHASE_SHOW_SEQUENCE;               //!< Фаза игры
static GamePhase pendingPhaseAfterEnter = PHASE_ENTER_SEQUENCE; //!< Фаза, в которую перейти после гашения последнего нажатия
static ShowSequenceSubPhase showSequenceSubPhase = SHOW_ELEMENT_LED_ON; //!< Подсостояние фазы показа
static uint8_t isNeedDisplayRendering = 0;                      //!< Флаг необходимости отрисовки дисплея
static uint8_t gameLevel = MIN_GAME_LEVEL;                      //!< Текущий уровень игры
static uint8_t gameCompletedItemIndex = 0;                      //!< Индекс выбранного пункта в меню завершения игры
static uint8_t gameOverItemIndex = 0;                           //!< Индекс выбранного пункта в меню проигрыша
static uint8_t gameSequenceLenght = 1;                          //!< Длина игровой последовательности
static uint8_t *pGameSequnce = NULL;                            //!< Указатель на массив с игровой последовательностью
static uint8_t showedElementOfSequenceIndex = 0;                //!< Индекс текущего элемента последовательности (при показе)
static uint8_t enteredElementsOfSequenceCounter = 0;            //!< Количество введенных элементов последовательности
static uint8_t lastEnteredElementOfSequence = 0;                //!< Значение последнего введенного элемента последовательности

//! \brief Таймеры, вынесенные в глобальную область
//!        для корректного сохранения и восстановления
static int16_t timerRemainingMs = 0;
static uint8_t isTimerActive = 0;

//! \brief Запуск отображения одного элемента последовательности
//! \param[in] ledIndex - индекс светодиода
static void ShowSequence_StartElement(uint8_t ledIndex)
{
    LedsDriver_Clear();   // Гасим все LED перед зажиганием одного

    LedsDriver_SetColor(ledIndex,
                        ledsColors[ledIndex].red,
                        ledsColors[ledIndex].green,
                        ledsColors[ledIndex].blue);
    LedsDriver_Show();

    BuzzersDriver_Stop(BUZZER_SMALL);
    BuzzersDriver_PlayTone(buzzer, notesFrequencies[ledIndex], LED_ON_PERIOD_IN_MS);
}

//! \brief Гашение светодиода и остановка звука
static void ShowSequence_StopElement(void)
{
    LedsDriver_Clear();
    LedsDriver_Show();

    BuzzersDriver_Stop(buzzer);
}

//! \brief Запуск светового эффекта проигрыша (красное мигание)
static void StartGameOverEffect(void)
{
    LedsEffectsParams params = { 0 };

    params.type       = LEDS_EFFECTS_BLINK;
    params.priority   = LEDS_EFFECTS_PRIORITY_HIGH;
    params.colorMode  = LEDS_EFFECTS_COLOR_SOLID;
    params.red1       = 255u;
    params.green1     = 0u;
    params.blue1      = 0u;
    params.durationMs = 0u;
    params.periodMs   = GAME_OVER_EFFECT_PERIOD_MS;
    params.count      = GAME_OVER_EFFECT_COUNT;

    LedsEffects_Start(&params);
}

//! \brief Запуск светового эффекта завершения уровня (зелёное заполнение)
static void StartLevelCompleteEffect(void)
{
    LedsEffectsParams params = { 0 };

    params.type       = LEDS_EFFECTS_PROGRESS;
    params.priority   = LEDS_EFFECTS_PRIORITY_NORMAL;
    params.colorMode  = LEDS_EFFECTS_COLOR_SOLID;
    params.red1       = 0u;
    params.green1     = 255u;
    params.blue1      = 0u;
    params.durationMs = LEVEL_COMPLETE_DELAY_MS;
    params.periodMs   = 0u;
    params.count      = 0u;

    LedsEffects_Start(&params);
}

//! \brief Запуск светового эффекта победы (мерцание искр)
static void StartGameCompletedEffect(void)
{
    LedsEffectsParams params = { 0 };

    params.type       = LEDS_EFFECTS_COLOR_SET;
    params.priority   = LEDS_EFFECTS_PRIORITY_HIGH;
    params.colorMode  = LEDS_EFFECTS_COLOR_SOLID;   // игнорируется
    params.durationMs = 0u;
    params.periodMs   = 0u;      // 0 → LEDS_EFFECTS_DEFAULT_COLOR_SET_PERIOD_MS (200)
    params.count      = 0u;

    LedsEffects_Start(&params);
}

//! \brief Инициализация игры
static void InitRepeatGame(void)
{
    LedsEffects_StopAll();

    LedsDriver_Clear();
    LedsDriver_Show();

    BuzzersDriver_StopAll();
    SyncPeriphery_StopAllFlashes();

    isNeedDisplayRendering = 1;

    gamePhase = PHASE_SHOW_SEQUENCE;
    pendingPhaseAfterEnter = PHASE_ENTER_SEQUENCE;
    showSequenceSubPhase = SHOW_ELEMENT_LED_ON;

    // Установка начального уровня
    gameLevel = MIN_GAME_LEVEL;

    // Сброс индекса текущего
    // элемента последовательности
    showedElementOfSequenceIndex = 0;

    enteredElementsOfSequenceCounter = 0;

    // Сброс таймеров
    timerRemainingMs = 0;
    isTimerActive = 0;

    // Инициализация параметров для
    // генерации последовательностей игры
    RepeatLevelGeneration_Init();

    // Генерация игровой последовательности
    pGameSequnce = RepeatLevelGeneration_GenerateLevel(gameLevel, &gameSequenceLenght);
}

//! \brief Отрисовка экрана на фазе ввода
//!        игровой последовательности игроком
//! \param[in] score - количество правильно введенных
//!                    элементов игровой последовательности
static void RenderGameScore(uint8_t score)
{
    // Строка "Рекорд"
    const char *record = "   РЕКОРД:";

    // Размер строки "Рекорд" при выводе на дисплей
    const uint8_t sizeOfRecord = 10;

    Lcd1602Driver_Clear();

    Lcd1602Driver_PrintCyrillicAt(LCD1602_ROW_1, 0, gameText[1]);
    Lcd1602Driver_PrintCyrillicAt(LCD1602_ROW_2, 0, record);

    Lcd1602Driver_SetCursor(LCD1602_ROW_2, sizeOfRecord);
    Lcd1602Driver_PrintNumber((int32_t)score);
}

//! \brief Инициализация игры
//! \param[in] previousState - предыдущее состояние приложения
static void RepeatGameInit(AppState previousState)
{
    // Остановка световых эффектов (например, "дыхания" из паузы)
    LedsEffects_StopAll();

    LedsDriver_Clear();
    LedsDriver_Show();

    if (APP_STATE_PAUSE == previousState)
    {
        // Восстановление игрового контекста
        gamePhase = gameSaveContext.currentGamePhase;
        gameLevel = gameSaveContext.currentGameLevel;
        timerRemainingMs = gameSaveContext.timerRemainingMs;
        showedElementOfSequenceIndex = gameSaveContext.showElementOfSequenceIndex;
        enteredElementsOfSequenceCounter = gameSaveContext.enterElementsOfSequenceCounter;
        lastEnteredElementOfSequence = gameSaveContext.lastEnterElementOfSequence;
        isTimerActive = gameSaveContext.isTimerActive;
        showSequenceSubPhase = (ShowSequenceSubPhase)gameSaveContext.showSequenceSubPhase;
        pendingPhaseAfterEnter = (GamePhase)gameSaveContext.pendingPhaseAfterEnter;

        // Переход в промежуточную фазу
        // перед продолжением игры
        gamePhase = PHASE_GAME_RESUME;

        timerRemainingMs = START_COUNTDOWN_VALUE_IN_MS;
        coundownStatus = COUNTDOWN_THREE_SECONDS;
    }
    else
    {
        // Инициализация игры
        InitRepeatGame();
    }

    isNeedDisplayRendering = 1;
}

//! \brief Обновление игры
//! \param[in] deltaMs - период обновления
//! \return Состояние приложения
static AppState RepeatGameUpdate(uint32_t deltaMs)
{
    switch (gamePhase)
    {
        case PHASE_SHOW_SEQUENCE:
        {
            if (0u == isTimerActive)
            {
                // Запуск отображения очередного элемента
                // (светодиод + звук) — выполняется один раз
                if ((NULL != pGameSequnce) &&
                    (showedElementOfSequenceIndex < gameSequenceLenght))
                {
                    uint8_t ledIndex = pGameSequnce[showedElementOfSequenceIndex];

                    ShowSequence_StartElement(ledIndex);

                    showSequenceSubPhase = SHOW_ELEMENT_LED_ON;

                    isTimerActive = 1u;
                    timerRemainingMs = LED_ON_PERIOD_IN_MS;
                }
            }
            else
            {
                timerRemainingMs -= (int16_t)deltaMs;
            }

            if ((0u != isTimerActive) && (timerRemainingMs <= 0))
            {
                if (SHOW_ELEMENT_LED_ON == showSequenceSubPhase)
                {
                    // Конец фазы "светодиод включен" —
                    // гасим светодиод и звук, ждем паузу
                    ShowSequence_StopElement();

                    showSequenceSubPhase = SHOW_ELEMENT_LED_OFF;

                    timerRemainingMs = LEDS_OFF_PERIOD_IN_MS;
                }
                else
                {
                    // Конец паузы — переход к следующему элементу
                    showedElementOfSequenceIndex++;

                    isTimerActive = 0u;

                    if (showedElementOfSequenceIndex >= gameSequenceLenght)
                    {
                        // Сброс индекса, переход к вводу
                        showedElementOfSequenceIndex = 0u;

                        isNeedDisplayRendering = 1u;

                        gamePhase = PHASE_ENTER_SEQUENCE;
                    }
                }
            }

            break;
        }

        case PHASE_ENTER_SEQUENCE:
        {
            // Если активен таймер затухания
            if (0u != isTimerActive)
            {
                timerRemainingMs -= (int16_t)deltaMs;

                if (timerRemainingMs < 0)
                {
                    isTimerActive = 0u;

                    // Выключение последнего включенного светодиода
                    LedsDriver_Clear();
                    LedsDriver_Show();

                    // Выключение зуммера
                    BuzzersDriver_Stop(buzzer);

                    if (PHASE_ENTER_SEQUENCE != pendingPhaseAfterEnter)
                    {
                        gamePhase = pendingPhaseAfterEnter;

                        if ((PHASE_GAME_LEVEL_COMPLETED == pendingPhaseAfterEnter) ||
                            (PHASE_GAME_COMPLETED == pendingPhaseAfterEnter))
                        {
                            enteredElementsOfSequenceCounter = 0u;
                        }

                        pendingPhaseAfterEnter = PHASE_ENTER_SEQUENCE;

                        isNeedDisplayRendering = 1u;
                    }
                }
            }

            break;
        }

        case PHASE_GAME_RESUME:
        {
            timerRemainingMs -= (int16_t)deltaMs;

            CoundownStatus newStatus = coundownStatus;

            if (timerRemainingMs > RESUME_COUNTDOWN_TWO_SECONDS_MS)
            {
                newStatus = COUNTDOWN_THREE_SECONDS;
            }
            else if (timerRemainingMs > RESUME_COUNTDOWN_ONE_SECOND_MS)
            {
                newStatus = COUNTDOWN_TWO_SECONDS;
            }
            else if (timerRemainingMs > 0)
            {
                newStatus = COUNTDOWN_ONE_SECOND;
            }

            if (newStatus != coundownStatus)
            {
                coundownStatus = newStatus;
                isNeedDisplayRendering = 1u;
            }

            if (timerRemainingMs <= 0)
            {
                // Возобновление игры

                // Восстановление игрового контекста для возобновления игры
                gamePhase = gameSaveContext.currentGamePhase;
                timerRemainingMs = gameSaveContext.timerRemainingMs;
                isTimerActive = gameSaveContext.isTimerActive;
                showSequenceSubPhase = (ShowSequenceSubPhase)gameSaveContext.showSequenceSubPhase;
                pendingPhaseAfterEnter = (GamePhase)gameSaveContext.pendingPhaseAfterEnter;

                // Сброс отсчета
                coundownStatus = COUNTDOWN_THREE_SECONDS;

                isNeedDisplayRendering = 1u;
            }

            break;
        }

        case PHASE_GAME_LEVEL_COMPLETED:
        {
            if (0u == isTimerActive)
            {
                isTimerActive = 1u;

                // Таймер для отсчета времени
                // нахождения игры в фазе завершения уровня
                timerRemainingMs = LEVEL_COMPLETE_DELAY_MS;

                isNeedDisplayRendering = 1u;

                // Выключение всех светодиодов
                LedsDriver_Clear();
                LedsDriver_Show();

                // Выключение зуммера
                BuzzersDriver_Stop(buzzer);

                // Отклик "Успех"
                BuzzersDriver_Success(buzzer);
                StartLevelCompleteEffect();
            }

            timerRemainingMs -= (int16_t)deltaMs;

            // Время нахождения в фазе
            // завершения уровня завершено
            if (timerRemainingMs < 0)
            {
                // Сброс таймера
                isTimerActive = 0u;

                // Остановка светового эффекта завершения уровня
                LedsEffects_Stop();

                // Генерация игровой последовательности для нового уровня
                pGameSequnce = RepeatLevelGeneration_GenerateLevel(gameLevel, &gameSequenceLenght);

                isNeedDisplayRendering = 1u;

                // Переход к фазе показа последовательности нового уровня
                showSequenceSubPhase = SHOW_ELEMENT_LED_ON;
                gamePhase = PHASE_SHOW_SEQUENCE;
            }

            break;
        }

        case PHASE_GAME_OVER:
        {
            if (0u == isTimerActive)
            {
                isTimerActive = 1u;

                StartGameOverEffect();

                BuzzersDriver_PlayMelody(buzzer, gameOverMelody, GAME_OVER_MELODY_COUNT);
            }

            break;
        }

        case PHASE_GAME_COMPLETED:
        {
            if (0u == isTimerActive)
            {
                isTimerActive = 1u;

                StartGameCompletedEffect();

                BuzzersDriver_PlayMelody(buzzer, gameCompletedMelody, GAME_COMPLETED_MELODY_COUNT);
            }

            break;
        }

        default:
        {
            break;
        }
    }

    // Обновление светового эффекта (игра владеет LED)
    if (0u == LedsEffects_IsFinished())
    {
        LedsEffects_Update();
    }

    return APP_STATE_GAME_REPEAT;
}

//! \brief Отрисовка текущего состояния игры на дисплее
static void RenderRepeatGame(void)
{
    if (0u == isNeedDisplayRendering)
    {
        return;
    }

    switch (gamePhase)
    {
        case PHASE_SHOW_SEQUENCE:
        {
            Lcd1602Driver_RenderLine(LCD1602_ROW_1, gameText[0], NO_CURSOR_RENDER);
            Lcd1602Driver_RenderLine(LCD1602_ROW_2, "", NO_CURSOR_RENDER);

            break;
        }

        case PHASE_ENTER_SEQUENCE:
        {
            RenderGameScore(enteredElementsOfSequenceCounter);

            break;
        }

        case PHASE_GAME_RESUME:
        {
            ResumeGame_RenderScreen(coundownStatus);

            break;
        }

        case PHASE_GAME_LEVEL_COMPLETED:
        {
            LevelCompleteWidget_RenderScreen(gameLevel);

            break;
        }

        case PHASE_GAME_OVER:
        {
            GameOverWidget_RenderScreen(gameOverItemIndex, gameLevel);

            break;
        }

        case PHASE_GAME_COMPLETED:
        {
            GameCompletedWidget_RenderScreen(gameCompletedItemIndex);

            break;
        }

        default:
        {
            break;
        }
    }

    isNeedDisplayRendering = 0u;
}

//! \brief Сброс игры
static void RepeatGameDeInit(void)
{
    LedsEffects_StopAll();

    // Гашение LED и остановка звука при уходе в паузу
    LedsDriver_Clear();
    LedsDriver_Show();
    BuzzersDriver_Stop(buzzer);

    // Если пауза случилась во время показа последовательности —
    // перезапустить показ текущего элемента после возобновления игры
    if (PHASE_SHOW_SEQUENCE == gamePhase)
    {
        isTimerActive = 0u;
        showSequenceSubPhase = SHOW_ELEMENT_LED_ON;
    }

    // Сохранение игрового контекста перед выходом из игры
    gameSaveContext.currentGamePhase = gamePhase;
    gameSaveContext.currentGameLevel = gameLevel;
    gameSaveContext.timerRemainingMs = timerRemainingMs;
    gameSaveContext.showElementOfSequenceIndex = showedElementOfSequenceIndex;
    gameSaveContext.enterElementsOfSequenceCounter = enteredElementsOfSequenceCounter;
    gameSaveContext.lastEnterElementOfSequence = lastEnteredElementOfSequence;
    gameSaveContext.isTimerActive = isTimerActive;
    gameSaveContext.showSequenceSubPhase = (uint8_t)showSequenceSubPhase;
    gameSaveContext.pendingPhaseAfterEnter = (uint8_t)pendingPhaseAfterEnter;
}

//! \brief Работа светодиода и зуммера
//!        при вводе последовательности
//! \param[in] button - кнопка, нажатая при
//!            вводе последовательности
static void SyncLedAndBuzzerInEnterSequencePhase(Buttons button)
{
    // Получение индекса кнопки
    uint8_t buttonIndex = (uint8_t)button;

    // Связывание индекса кнопки и светодиода
    // (-1, так как первая кнопка не игровая)
    uint8_t ledIndex = buttonIndex - 1u;

    // Включение светодиода
    LedsDriver_SetColor(ledIndex, ledsColors[ledIndex].red,
                        ledsColors[ledIndex].green, ledsColors[ledIndex].blue);

    LedsDriver_Show();

    BuzzersDriver_Stop(BUZZER_SMALL);

    // Проигрыш ноты на зуммере
    BuzzersDriver_PlayTone(buzzer, notesFrequencies[ledIndex], LED_ON_PERIOD_IN_MS);
}

//! \brief Проигрывание клика навигации,
//!        если мелодия на большом зуммере не активна
static void PlayNavigationClick(void)
{
    if (0u == BuzzersDriver_IsPlaying(buzzer))
    {
        SyncPeriphery_Click(EFFECT_OFF);
    }
}

//! \brief Обработка нажатий на кнопку в игре
//! \param[in] button - текущая кнопка
//! \param[in] event - состояние кнопки
//! \return Состояние приложения
static AppState RepeatGameButtonsProcessing(Buttons button, ButtonsDriverEvent event)
{
    // Следующее состояние приложения
    AppState nextState = APP_STATE_GAME_REPEAT;

    if (event != BUTTONS_DRIVER_EVENT_SHORT)
    {
        return nextState;
    }

    switch (gamePhase)
    {
        case PHASE_ENTER_SEQUENCE:
        {
            // Если уже ожидаем завершения показа последнего нажатия —
            // новые нажатия игнорируются
            if (PHASE_ENTER_SEQUENCE != pendingPhaseAfterEnter)
            {
                break;
            }

            // Выключение всех светодиодов
            // (в один момент времени может быть включен только
            // один светодиод, другие должны быть выключены)
            LedsDriver_Clear();
            LedsDriver_Show();

            // Работа светодиода и зуммера
            // при вводе последовательности
            SyncLedAndBuzzerInEnterSequencePhase(button);

            // Запуск таймера затухания
            isTimerActive = 1u;
            timerRemainingMs = LED_ON_PERIOD_IN_MS;

            // Определение последнего введенного
            // элемента последовательности
            lastEnteredElementOfSequence = (uint8_t)button - 1u;

            // Проверка правильности нажатия
            if (lastEnteredElementOfSequence == pGameSequnce[enteredElementsOfSequenceCounter])
            {
                // Введен правильный элемент
                enteredElementsOfSequenceCounter++;

                isNeedDisplayRendering = 1u;

                // Если введен последний элемент последовательности
                if (enteredElementsOfSequenceCounter >= gameSequenceLenght)
                {
                    // Повышение уровня игры
                    gameLevel++;

                    if (gameLevel > MAX_GAME_LEVEL)
                    {
                        gameLevel = MIN_GAME_LEVEL;

                        gameCompletedItemIndex = 0u;

                        // Переход в фазу завершения игры
                        // произойдет после гашения последнего нажатия
                        pendingPhaseAfterEnter = PHASE_GAME_COMPLETED;
                    }
                    else
                    {
                        // Переход в фазу завершения уровня
                        // произойдет после гашения последнего нажатия
                        pendingPhaseAfterEnter = PHASE_GAME_LEVEL_COMPLETED;
                    }
                }
            }
            else
            {
                isNeedDisplayRendering = 1u;

                gameOverItemIndex = 0u;

                // Переход в фазу проигрыша
                // произойдет после гашения последнего нажатия
                pendingPhaseAfterEnter = PHASE_GAME_OVER;
            }

            break;
        }

        case PHASE_GAME_LEVEL_COMPLETED:
        {
            if (ENTER_BUTTON == button)
            {
                // Досрочное завершение фазы уровня
                isTimerActive = 0u;

                // Остановка светового эффекта завершения уровня
                LedsEffects_Stop();

                // Генерация последовательности для нового уровня
                pGameSequnce = RepeatLevelGeneration_GenerateLevel(gameLevel, &gameSequenceLenght);

                isNeedDisplayRendering = 1u;

                showSequenceSubPhase = SHOW_ELEMENT_LED_ON;
                gamePhase = PHASE_SHOW_SEQUENCE;
            }

            break;
        }

        case PHASE_GAME_OVER:
        {
            switch (button)
            {
                case UP_BUTTON:
                {
                    PlayNavigationClick();

                    if (1u == gameOverItemIndex)
                    {
                        isNeedDisplayRendering = 1u;

                        gameOverItemIndex = 0u;
                    }

                    break;
                }

                case DOWN_BUTTON:
                {
                    PlayNavigationClick();

                    if (0u == gameOverItemIndex)
                    {
                        isNeedDisplayRendering = 1u;

                        gameOverItemIndex = 1u;
                    }

                    break;
                }

                case ENTER_BUTTON:
                {
                    if (0u == gameOverItemIndex)
                    {
                        // Инициализация игры
                        InitRepeatGame();
                    }
                    else if (1u == gameOverItemIndex)
                    {
                        // Сброс индекса
                        gameOverItemIndex = 0u;

                        // Выход в меню выбора игр
                        nextState = APP_STATE_GAME_SELECT;

                        PlayNavigationClick();
                    }

                    break;
                }

                default:
                {
                    break;
                }
            }

            break;
        }

        case PHASE_GAME_COMPLETED:
        {
            switch (button)
            {
                case UP_BUTTON:
                {
                    PlayNavigationClick();

                    if (1u == gameCompletedItemIndex)
                    {
                        isNeedDisplayRendering = 1u;

                        gameCompletedItemIndex = 0u;
                    }

                    break;
                }

                case DOWN_BUTTON:
                {
                    PlayNavigationClick();

                    if (0u == gameCompletedItemIndex)
                    {
                        isNeedDisplayRendering = 1u;

                        gameCompletedItemIndex = 1u;
                    }

                    break;
                }

                case ENTER_BUTTON:
                {
                    if (0u == gameCompletedItemIndex)
                    {
                        // Инициализация игры
                        InitRepeatGame();
                    }
                    else if (1u == gameCompletedItemIndex)
                    {
                        // Сброс индекса
                        gameCompletedItemIndex = 0u;

                        // Выход в меню выбора игр
                        nextState = APP_STATE_GAME_SELECT;

                        PlayNavigationClick();
                    }

                    break;
                }

                default:
                {
                    break;
                }
            }

            break;
        }

        default:
        {
            break;
        }
    }

    return nextState;
}

//! \brief Структура из указателей на функции для работы с игрой
const AppScreen repeatGame =
{
    .Init = RepeatGameInit,                   //!< Инициализация состояния игры
    .Update = RepeatGameUpdate,               //!< Обновление состояния игры
    .Render = RenderRepeatGame,               //!< Отрисовка состояния игры
    .DeInit = RepeatGameDeInit,               //!< Сброс состояния игры
    .OnButton = RepeatGameButtonsProcessing,  //!< Обработка нажатий на кнопки в игре
    .ownsLeds = 1u                            //!< Игра сама управляет LED (SyncPeriphery/LedsEffects не тикаются)
};

//! \brief Получение адреса структуры
//!        указателей на функции для работы с игрой "Повтор"
//! \return Адрес структуры указателей на функции для работы с игрой "Повтор"
const AppScreen * RepeatGame_GetRepeatGameStructPointer(void)
{
    return &repeatGame;
}
