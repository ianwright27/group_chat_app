/*
user.h
-------
Interface (public API) for user management
Declares the Session struct and all user-related functions 

*/

#ifndef USER_H
#define USER_H

#include "constants.h"

/*
SESSION_STRUCT -> "currently logged in user"
*/
typedef struct {
    char active_user[MAX_USERNAME_LEN]; /* USERNAME of current user*/
    int is_logged_in; // 0 => not logged in, 1 => logged in
} Session; 

/*
FUNCTION DECLARATIONS 
=========================
tells compiler -> "this function exists trust me"
*/

/*
user_register - creating a new account 
RETURNS SUCCESS, ERR_INVALID_INPUT, ERR_DUPLICATE, ERR_FILE_OPEN
*/
int user_register(const char *username); 

/*
user_login - set the active session user
Parameters:
[session] - pointer to the Session struct to update 
[username] - the username to log in as 
*/
int user_login(Session *session, const char *username); 

/*
user_logout - Clear the session 
Parameters: 
[session] - the pointer to the session struct to clear
Returns: SUCCESS (0)
*/
int user_logout(Session *session); 

/*
user_list_all - Print all registered users to stdout
Returns number of users printed or ERR_FILE_OPEN
*/
int user_list_all(void); 

#endif /* USER_H */