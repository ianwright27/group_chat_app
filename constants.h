/*
    constants.h
    ---------------
    - Central definitions for buffer sizes, control paths and return codes
    - Every other file includes this header
*/

#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <stddef.h> // for size_t

/*
    BUFFER/STRING SIZE LIMITS
    * All sizes include +1 for the null terminator '\0'
*/ 
#define MAX_USERNAME_LEN 32
#define MAX_GROUPNAME_LEN 64 
#define MAX_MESSAGE_LEN 512
#define MAX_LINE_LEN 768
#define MAX_FIELD_LEN 128
#define MAX_FIELDS 8
#define MAX_HISTORY 200 /* max messages to load for history display */
#define MAX_COMMAND_LEN 768 /* accounting for sending message commands */
#define MAX_ARG_LEN 512 /* for a single CLI Argument*/ 
#define MAX_ARGS 5 /* max number of arguments to a command */

/*
FILE PATHS
All database files go inside the 'data/' directory
*/
#define DATA_DIR "data"
#define USERS_FILE "data/users.txt"
#define GROUPS_FILE "data/groups.txt"
#define MEMBERSHIPS_FILE "data/memberships.txt"
#define MESSAGES_FILE "data/messages.txt"

/*
    DATABASE DELIMITER
    text-based database, we need a delimiter
    - this character must NOT appear in user input EVER!
*/
#define DB_DELIM '|'

/*
    RETURN CODES
    -> success or failure
*/
#define SUCCESS 0 /* operation completed successfully*/
#define ERR_INVALID_INPUT -1 /* Bad Input (empty string, illegal char)*/ 
#define ERR_NOT_FOUND -2
#define ERR_DUPLICATE -3
#define ERR_FILE_OPEN -4
#define ERR_FILE_WRITE -5
#define ERR_NOT_LOGGED_IN -6
#define ERR_PERMISSION -7
#define ERR_BUFFER_OVERFLOW -8 /* Input too long for buffer */


/*
    DISPLAY CONSTANTS 
    --> defaul values for display behaviour
*/

#define DEFAULT_HISTORY_LIMIT 20 /* Show last 20 messages if limit not specified */

#endif /* CONSTANTS_H */
