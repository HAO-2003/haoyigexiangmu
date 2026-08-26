#ifndef USER_MANAGEMENT_H
#define USER_MANAGEMENT_H

#include <stdio.h>

// 会员类型枚举
typedef enum {
    TIME_CARD,    // 次卡
    MONTHLY_CARD, // 月卡
    YEARLY_CARD   // 年卡
} CardType;

// 将界面中的 1-3 选项转换为从 0 开始的会员类型枚举
int cardTypeFromMenuChoice(int choice, CardType* type);

// 会员结构体
typedef struct {
    char cardId[20];      // 卡号
    char userId[20];      // 用户ID
    char name[20];        // 姓名
    char gender[5];       // 性别
    char birthday[15];    // 生日(YYYY-MM-DD)
    char phone[20];       // 手机号
    char registerTime[30];// 注册时间
    CardType type;        // 会员类型
    char expiryDate[15];  // 有效期(YYYY-MM-DD)
    int isActive;         // 是否有效(1-有效，0-已注销)
} Member;

// 管理员结构体
typedef struct {
    char username[20];    // 用户名
    char password[20];    // 密码
    int isAdmin;          // 是否为管理员
} Admin;

// 出入场记录结构体
typedef struct {
    char cardId[20];      // 卡号
    char enterTime[30];   // 入场时间
    char exitTime[30];    // 离场时间
    int isIn;             // 是否在场(1-在场，0-已离场)
} Record;

// 管理员相关函数
int registerAdmin(const char* username, const char* password);
int loginAdmin(const char* username, const char* password);
int isAdminLoggedIn();
void logoutAdmin();

// 会员相关函数
int addMember(Member* member);
int deleteMember(const char* cardId);
int updateMember(const char* cardId, Member* newMember);
Member* findMemberByCardId(const char* cardId);
Member* findMemberByUserId(const char* userId);
Member* findMemberByName(const char* name);
Member* findMemberByPhone(const char* phone);
void listAllMembers();

// 出入场相关函数
int memberEnter(const char* cardId);
int memberExit(const char* cardId);
void listMemberRecords(const char* cardId);

// 数据存储函数
int loadUserData();
int saveUserData();
int loadRecords();
int saveRecords();

#endif
