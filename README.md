#Tugas Besar Algoritma dan Pemrograman 2
# Groddit

<p align="center">
  <img src="doc/groddit.png" alt="Groddit Banner" width="350">
</p>

## 📚 Overview

**Groddit** (Gro’s Digital Discussion Terminal) is a social media platform built as a Command Line Interface (CLI) application for fulfilling Tugas Besar Algoritma dan Pemrograman 2. Developed entirely in C, this project implements various Abstract Data Types (ADT) including linked lists, trees, graphs, tries, and heaps to manage users, posts, comments, voting systems, and social connections.

---

## 👥 Authors

| Name                      | Student ID |
| ------------------------- | :--------: |
| Tengku Naufal Saqib       |  13524012  |
| Muhammad Nafis Habibi     |  13524018  |
| Muhammad Nur Majiid       |  13524028  |
| Emilio Justin             |  13524043  |
| Narendra Dharma Wistara   |  13524044  |

---

## ✨ Features
- User Registration & Authentication
- Profile Management
- Post Creation & Deletion
- Subgroddit (Community) Management
- Nested Comment System
- Upvote/Downvote Voting System
- Social Features (Follow/Unfollow)
- Friend Recommendation
- Feed Display with Sorting Options
- Advanced Search (User, Post, Subgroddit)
- Content Moderation System
- Data Persistence with Security (Save/Load)

---

## 💻 How to Run

### Prerequisites
- GCC (GNU Compiler Collection)
- Make

### Build & Run
```bash
make clean && make run
```

### Build Only
```bash
make
```

### Clean Build Files
```bash
make clean
```

---

## 📁 Project Structure

```
IF2110-Tubes-01/
├── README.md
├── Makefile
├── .gitignore
├── bin/                          
├── build/                        
├── src/                         
│   ├── main.c
│   ├── main.h
│   ├── adt/                      
│   │   ├── comment/              
│   │   ├── datetime/             
│   │   ├── graph/                
│   │   ├── heap/                 
│   │   ├── linked-list/          
│   │   ├── mesin-abstrak/        
│   │   ├── social/               
│   │   ├── tree/                 
│   │   ├── trie/                 
│   │   ├── user/                 
│   │   └── voting/               
│   ├── core/                     
│   │   ├── badword/           
│   │   ├── comment/         
│   │   ├── feed/     
│   │   ├── help/                 
│   │   ├── perintah/       
│   │   ├── post/              
│   │   ├── profil/             
│   │   ├── search/               
│   │   ├── social/         
│   │   ├── subgrodit/
│   │   ├── users/       
│   │   └── vote/   
│   └── utils/               
│       ├── encrypt/           
│       ├── hash/             
│       ├── string/      
│       └── style/         
├── data/                 
├── test/                       
└── doc/                         
```

---
