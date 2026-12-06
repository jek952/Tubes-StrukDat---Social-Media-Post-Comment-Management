#ifndef SOSMED_H_INCLUDED
#define SOSMED_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

// CHILD (SLL - KOMENTAR)
struct Comment {
    string idComment;
    string username;
    string isiKomentar;
    int likes;
};

struct elmChild {
    Comment info;
    elmChild* next;
};

typedef elmChild* adrChild;

struct ListChild {
    adrChild first;
};

// PARENT (DLL - POSTINGAN)
struct Post {
    string idPost;
    string caption;
    int likes;
};

struct elmParent {
    Post info;
    ListChild comments; // Penghubung MLL ke Child List
    elmParent* next;    // DLL next
    elmParent* prev;    // DLL prev
};

typedef elmParent* adrParent;

struct ListParent {
    adrParent first;
    adrParent last;
};

// FUNGSI & PROSEDUR
void createListParent(ListParent &L);
void clearAll(ListParent &L);
adrParent createParent(string idPost, string caption, int likes);
void insertParent(ListParent &L, adrParent P);
bool deleteParent(ListParent &L, string idPost);
adrParent findParent(ListParent L, string idPost);
void printParent(ListParent L);
void printParentReverse(ListParent L);

adrChild createChild(string idComment, string username, string isiKomentar, int likes);
void insertChild(adrParent P, adrChild C);
bool deleteChild(adrParent P, string idComment);
adrChild findChild(adrParent P, string idComment);
void printChild(adrParent P);
void printAll(ListParent L);
int countComments(adrParent P);
void likePost(adrParent P);
void likeComment(adrChild C);

adrParent findMostLikedPost(ListParent L);
void searchCommentsByUsername(ListParent L, string username);
void showStatistics(ListParent L);

#endif