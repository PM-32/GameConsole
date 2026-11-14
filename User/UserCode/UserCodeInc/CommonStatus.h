#ifndef INC_COMMON_STATUS_H_
#define INC_COMMON_STATUS_H_

#ifdef __cplusplus
extern "C"
{
#endif

//! \brief Статус выполнения операции
typedef enum
{
    SUCCESS_STATUS = 0,     //!< Операция выполнена успешно
    ERROR_STATUS            //!< Ошибка при выполнении операции
} OperationStatus;

#ifdef __cplusplus
}
#endif

#endif // INC_COMMON_STATUS_H_
