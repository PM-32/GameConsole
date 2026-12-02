#ifndef INC_GAMES_COMMON_H_
#define INC_GAMES_COMMON_H_

#ifdef __cplusplus
extern "C"
{
#endif

#define REPEAT_GAME_BIT_MASK        (1 << REPEAT_GAME)      //!< Битовая маска игры "Повтор"
#define FIREFLIES_GAME_BIT_MASK     (1 << FIREFLIES_GAME)   //!< Битовая маска игры "Светляки"
#define MELODY_GAME_BIT_MASK        (1 << MELODY_GAME)      //!< Битовая маска игры "Мелодия"
#define INTERVAL_GAME_BIT_MASK      (1 << INTERVAL_GAME)    //!< Битовая маска игры "Интервал"
#define MEMORY_GAME_BIT_MASK        (1 << MEMORY_GAME)      //!< Битовая маска игры "Памаять"

//! \brief Игры консоли
typedef enum
{
    REPEAT_GAME = 0,    //!< Игра "Повтор"
    FIREFLIES_GAME,     //!< Игра "Светляки"
    MELODY_GAME,        //!< Игра "Мелодия"
    INTERVAL_GAME,      //!< Игра "Интервал"
    MEMORY_GAME         //!< Игра "Память"
} GamesId;

#ifdef __cplusplus
}
#endif

#endif // INC_GAMES_COMMON_H_
