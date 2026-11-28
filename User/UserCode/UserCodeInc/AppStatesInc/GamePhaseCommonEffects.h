#ifndef INC_GAME_PHASE_COMMON_EFFECTS_H_
#define INC_GAME_PHASE_COMMON_EFFECTS_H_

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>

//! \brief Инициализация модуля (сброс эффектов, мелодий и вспышек)
//! \note Идемпотентна. Вызывать при старте/рестарте игры и при входе из паузы.
void GamePhaseCommonEffects_Init(void);

//! \brief Отклик проигрыша: красное мигание (3 вспышки) + мелодия проигрыша
void GamePhaseCommonEffects_GameOver(void);

//! \brief Отклик завершения уровня: зелёный прогресс + звук успеха
//! \param[in] durationMs - длительность эффекта прогресса, мс
void GamePhaseCommonEffects_LevelCompleted(uint16_t durationMs);

//! \brief Отклик победы: переключение цветов из набора + фанфара
void GamePhaseCommonEffects_GameCompleted(void);

//! \brief Клик навигации (если мелодия на большом зуммере не играет)
void GamePhaseCommonEffects_NavigationClick(void);

#ifdef __cplusplus
}
#endif

#endif // INC_GAME_PHASE_COMMON_EFFECTS_H_
