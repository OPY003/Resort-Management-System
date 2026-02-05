#ifndef LOGIN_H
#define LOGIN_H

#include <stdint.h>
#include "config.h"

/**
 * @brief Represents the role of a user.
 */
typedef enum
{
    ROLE_NONE = 0,        /**< No role assigned. */
    ROLE_MANAGER = 1,     /**< Manager role. */
    ROLE_RECEPTIONIST = 2 /**< Receptionist role. */
} UserRole;

/**
 * @brief Flags to represent user status and role.
 */
typedef struct {
    uint8_t role : 2;      /**< User role (up to 3 values). */
    uint8_t isActive : 1;  /**< Whether the user account is active. */
    uint8_t reserved : 5;  /**< Reserved bits for future use. */
} UserFlags;

/**
 * @brief Node structure for storing user login information.
 */
typedef struct UserNode {
    char username[32];         /**< Username string (max 31 characters + null). */
    char password[32];         /**< Password string (max 31 characters + null). */
    UserFlags flags;           /**< Flags containing user role and active status. */
    struct UserNode* next;     /**< Pointer to the next user node. */
} UserNode;

/**
 * @brief Adds a new user to the linked list.
 *
 * @param head Pointer to the head pointer of the user linked list.
 * @param username The username of the new user.
 * @param password The password of the new user.
 * @param role The role to assign (e.g., manager or receptionist).
 * @param isActive Whether the account should be active (1) or inactive (0).
 */
void addUser(UserNode** head, const char* username, const char* password, UserRole role, uint8_t isActive);

/**
 * @brief Authenticates a user based on username and password.
 *
 * @param head The head of the user linked list.
 * @param username The username to check.
 * @param password The password to check.
 * @return UserRole Returns the user's role if login is successful, otherwise ROLE_NONE.
 */
UserRole Access(UserNode* head, const char* username, const char* password);

/**
 * @brief Frees the memory used by the user linked list.
 *
 * @param head The head of the list to free.
 */
void freeUserList(UserNode* head);

/**
 * @brief Displays the admin panel after successful login.
 */
void adminPanel();

/**
 * @brief Displays the receptionist panel after successful login.
 */
void receptionistPanel();

#endif // LOGIN_H
