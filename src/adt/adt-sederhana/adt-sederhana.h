#include <stdio.h>

#define MAX_ID 50
#define MAX_LENGTH 255
#define MAX_PASSWORD 20

struct dateTime
{
    int tahun;
    int bulan;
    int hari;
    int jam;
    int menit;
};

struct user
{
    char user_id[MAX_ID];
    char username[MAX_LENGTH];
    char password[MAX_PASSWORD];
    int karma;
    dateTime created_at;
}User;

struct voting
{
    int user_id;
    char target_type[MAX_LENGTH];
    char target_id[MAX_ID];
    char vote_type[MAX_LENGTH];
}voting;

struct subgrodit
{
    char subgrodit_id[MAX_ID];
    char nama[MAX_LENGTH];
};


struct post
{
    char post_id[MAX_ID];
    char subgrodit_id[MAX_ID];
    char author_id[MAX_ID];
    char title[MAX_LENGTH];
    char* content;
    dateTime created_at;
    int upvotes;
    int downvotes;
}post;

struct social
{
    char follower_id[MAX_ID];
    char following_id[MAX_ID];
}social;

struct comment
{
    int comment_id;
    char post_id[MAX_ID];
    char author_id[MAX_ID];
    int parent_comment_id;
    char* content;
    int upvotes;
    int downvotes;
}comment;




