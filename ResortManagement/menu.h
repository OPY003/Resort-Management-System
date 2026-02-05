#ifndef MENU_H
#define MENU_H

#include "resort.h"
#include "room.h"
#include "guest.h"
#include "login.h"
#include "config.h"

/**
 * @brief Displays the main menu of the hotel management system.
 */
void displayMainMenu(void);

/**
 * @brief Handles user login and redirects to appropriate panel based on role.
 */
void handleLogin(void);

/**
 * @brief Runs the admin control panel after successful admin login.
 */
void runAdminPanel(void);

/**
 * @brief Runs the receptionist control panel after successful receptionist login.
 */
void runReceptionistPanel(void);

/**
 * @brief Displays admin-specific options and operations.
 */
void adminPanel(void);

/**
 * @brief Displays receptionist-specific options and operations.
 */
void receptionistPanel(void);

/**
 * @brief Global pointer to the head of the user list.
 */
extern UserNode* userListHead;

/**
 * @brief Global array holding all room information.
 */
extern Room rooms[MAX_ROOMS];

/**
 * @brief Global array holding all guest information.
 */
extern Guest guests[MAX_GUESTS];

/**
 * @brief Global Resort structure instance.
 */
extern Resort resort;

#endif // MENU_H
