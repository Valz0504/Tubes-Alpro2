#include <stdio.h>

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
    char user_id[50];
    char* username;
    char* password;
    int karma;
    dateTime created_at;
}User;

struct voting
{
    int user_id;
    char target_type[50];
    char target_id[50];
    char vote_type[50];
}voting;

struct subgrodit
{
    char subgrodit_id[50];
    void* nama;
};


struct post
{
    char post_id[50];
    char subgrodit_id[50];
    char author_id[50];
    char* title;
    char* content;
    dateTime created_at;
    int upvotes;
    int downvotes;
}post;

struct social
{
    char follower_id[50];
    char following_id[50];
}social;

struct comment
{
    int comment_id;
    char post_id[50];
    char author_id[50];
    int parent_comment_id;
    char* content;
    int upvotes;
    int downvotes;
}comment;




