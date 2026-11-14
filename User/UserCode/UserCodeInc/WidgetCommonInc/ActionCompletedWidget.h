#ifndef INC_ACTION_COMPLETED_WIDGET_H_
#define INC_ACTION_COMPLETED_WIDGET_H_

#ifdef __cplusplus
extern "C"
{
#endif

//! \brief Статус выполнения действия
typedef enum
{
    ACTION_COMPLETED_SUCCESS = 0,   //!< Действие выполнено успешно
    ACTION_COMPLETED_ERROR          //!< Действие выполнено не успешно
} ActionCompletedStatus;

//! \brief Отрисовка экрана при успешном выполнении действия
//! \param[in] status - статус выполнения действия
void ActionCompletedWidget_RenderScreen(ActionCompletedStatus status);

#ifdef __cplusplus
}
#endif

#endif // INC_ACTION_COMPLETED_WIDGET_H_
