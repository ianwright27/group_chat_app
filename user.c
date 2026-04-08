/*
user.c
-----------
Implementation of user registration, login, logout, and listing. 

Dependencies:
---------------
-> file_db.h (for reading/writing users.txt)
-> constants.h (for constants)
-> stdio.h, string.h, time.h (standard libraries) 
*/

#include <stdio.h>
#include <string.h>
#include <time.h>

#include "constants.h"
#include "user.h"
#include "file_db.h"

/*
===============================================
user_register
===============================================
*/
int user_register(const char *username) {
    char record[MAX_LINE_LEN]; 
    time_t now; 

    /* input validation */
    /* Check for NULL pointer */
    if (username == NULL) {
        fprintf(stderr, "Error: username is NULL. \n"); 
        return ERR_INVALID_INPUT; 
    }

    /* check for an empty string */
    if (username[0] == '\0') {
        printf("Error: Username cannot be empty. \n"); 
        return ERR_INVALID_INPUT; 
    }

    /* Check length of string - strlen counts up to MAX_USERNAME_LEN-1 chars */
    if (strlen(username) >= MAX_USERNAME_LEN-1) {
        printf("Error: username is too long (max %d characters).\n", MAX_USERNAME_LEN-2); 
        return ERR_BUFFER_OVERFLOW; 
    }

    /* check for the pipe character - DB_DELIM (our delimiter) */
    /* strchr returns non-NULL if the character is found */
    if (strchr(username, DB_DELIM) != NULL) {
        printf("Error: username cannot contain '|' character. \n"); 
        return ERR_INVALID_INPUT; 
    }

    /* --- check for duplicate --- */
    /* db_record_exists scans field 0 of USERS_FILE for an exact match */
    if (db_record_exists(USERS_FILE, username, 0)) {
        printf("Error: Username '%s' is already taken. \n", username); 
        return ERR_DUPLICATE; 
    }

    /* --- build and write the record --- */
    /* 
        time(NULL) returns the current time as seconds since Unix epoch 
        (unix timestamp) 
    */
    now = time(NULL);  

    /* 
        snprintf safely builds a formatted string into 'record'. 
        The (long) cast is needed because time_t might be 32 or 64 bits. 
        depending on the platform; casting to long is a safe way to print it. 
        Format: "alice"|1700001234"
    */
   snprintf(record, sizeof(record), "%s|%ld", username, (long)now); 

   if (db_append_record(USERS_FILE, record) != SUCCESS) {
    printf("Error: Could not save the user record. Check file permissions. \n"); 
    return ERR_FILE_OPEN; 
   }

   printf("User '%s' registered successfully.\n", username); 
   return SUCCESS;
}


/*
===============================================
user_login
===============================================
*/

int user_login(Session *session, const char *username) {
    /* Check for NULL session pointer */
    if (session == NULL || username == NULL) {
        return ERR_INVALID_INPUT; 
    }

    if (username[0] == '\0') {
        printf("Error: Username cannot be empty.\n"); 
        return ERR_INVALID_INPUT; 
    }

    /* Check that the user actually exists in the database */
    if (!db_record_exists(USERS_FILE, username, 0)) {
        printf("Error: User '%s' not found. Please register first.\n", username); 
        return ERR_NOT_FOUND; 
    }

    /* 
    Set the session fields. 
    strncpy() 
    */
   strcpy(session->active_user, username); 
   session->active_user[MAX_USERNAME_LEN - 1] = '\0'; 
   session->is_logged_in = 1; // logged in 

   printf("Logged in as '%s'. \n", session->active_user); 
   return SUCCESS; 
}

