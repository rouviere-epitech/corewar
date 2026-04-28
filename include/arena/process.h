/*
** EPITECH PROJECT, 2026
** arena/process.h
** File description:
** Process management in the arena
*/
#ifndef PROCESS_H_
    #define PROCESS_H_
    #include "arena/player.h"
    #define REG_NUMBER 16

typedef struct process_s {
    int pc;
    int carry;
    int registers[REG_NUMBER];
    player_t *owner;
} process_t;

process_t *process_create(player_t *player);
void process_destroy(process_t *process);

#endif /* !PROCESS_H_ */
