#include <stdio.h>
#include <stdlib.h>

#define MAXusers 10
#define MAXfollows 20

struct User {
    int uid;
    char uname[50];
};


struct Follow {
    int follower_id; 
    int followed_id; 
};


struct User users[MAXusers];
int user_count = 0;

struct Follow follow_table[MAXfollows];
int follow_count = 0;


void addUser(int userID, const char* userNAME) {
    if (user_count < MAXusers) {
        users[user_count].uid = userID;
    
        int i = 0;
        while (userNAME[i] != '\0' && i < 49) {
            users[user_count].uname[i] = userNAME[i];
            i++;
        }
        users[user_count].uname[i] = '\0';
        user_count++;
    }
}


void follow(int userID1, int userID2) {
  
    for (int i = 0; i < follow_count; i++) {
        if (follow_table[i].follower_id == userID1 && follow_table[i].followed_id == userID2) {
            printf("User %d already follows User %d.\n", userID1, userID2);
            return;
        }
    }
    
    if (follow_count < MAXfollows) {
        follow_table[follow_count].follower_id = userID1;
        follow_table[follow_count].followed_id = userID2;
        follow_count++;
        printf("User %d followed User %d.\n", userID1, userID2);
    }
}


void unfollow(int userID1, int userID2) {
    for (int i = 0; i < follow_count; i++) {
        if (follow_table[i].follower_id == userID1 && follow_table[i].followed_id == userID2) {

            for (int j = i; j < follow_count - 1; j++) {
                follow_table[j] = follow_table[j + 1];
            }
            follow_count--;
            printf("User %d unfollowed User %d.\n", userID1, userID2);
            return;
        }
    }
    printf("Follow relation not found.\n");
}

void FollowTable() {
    printf("\n--- Follow Table ---\n");
    printf("[uid] -> [uid]\n");
    for (int i = 0; i < follow_count; i++) {
        printf("  %d   ->   %d\n", follow_table[i].follower_id, follow_table[i].followed_id);
    }
    printf("--------------------\n\n");
}

int main() {
    addUser(1, "UserA");
    addUser(2, "UserB");
    addUser(3, "UserA");
    addUser(4, "UserB");
    addUser(5, "UserA");
    addUser(6, "UserB");

    follow(1, 2);
    follow(2, 3);
    follow(3, 4);
    follow(4, 5);
    follow(5, 6);
    follow(6, 7);

    FollowTable();
    unfollow(5, 6);
    unfollow(6, 7);
    unfollow(1, 2);
    unfollow(3, 4);

    FollowTable();

    return 0;
}