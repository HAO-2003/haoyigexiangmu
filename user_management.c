#include "user_management.h"
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <ctype.h>

// 全局变量
#define MAX_MEMBERS 1000
#define MAX_ADMINS 100
#define MAX_RECORDS 5000

static Member members[MAX_MEMBERS];
static int memberCount = 0;

static Admin admins[MAX_ADMINS];
static int adminCount = 0;
static int currentAdminIndex = -1;  // 当前登录管理员索引，-1表示未登录

static Record records[MAX_RECORDS];
static int recordCount = 0;

// 定义一个结构体用于合并存储管理员和会员数据
typedef struct {
    int adminCount;
    Admin admins[MAX_ADMINS];
    int memberCount;
    Member members[MAX_MEMBERS];
} UserData;

// 使用凯撒位移混淆密码；这不是可用于生产环境的安全加密
void encryptPassword(const char* plain, char* encrypted, int size) {
    // 实际应用中应改用带盐的密码哈希算法
    int len = strlen(plain);
    for (int i = 0; i < len && i < size - 1; i++) {
        encrypted[i] = plain[i] + 3; // 每个字符ASCII值加3
    }
    encrypted[len < size - 1 ? len : size - 1] = '\0';
}

int cardTypeFromMenuChoice(int choice, CardType* type) {
    if (type == NULL || choice < 1 || choice > 3) {
        return 0;
    }

    *type = (CardType)(choice - 1);
    return 1;
}

// 密码解密函数
void decryptPassword(const char* encrypted, char* plain, int size) {
    int len = strlen(encrypted);
    for (int i = 0; i < len && i < size - 1; i++) {
        plain[i] = encrypted[i] - 3; // 每个字符ASCII值减3
    }
    plain[len < size - 1 ? len : size - 1] = '\0';
}

// 管理员相关函数实现
int registerAdmin(const char* username, const char* password) {
    // 检查是否已存在该管理员
    for (int i = 0; i < adminCount; i++) {
        if (strcmp(admins[i].username, username) == 0) {
            printf("错误：该管理员用户名已存在！\n");
            return 0;
        }
    }
    
    // 检查是否达到最大管理员数量
    if (adminCount >= MAX_ADMINS) {
        printf("错误：已达到最大管理员数量！\n");
        return 0;
    }
    
    // 添加新管理员
    strcpy(admins[adminCount].username, username);
    
    // 加密密码
    char encrypted[50];
    encryptPassword(password, encrypted, sizeof(encrypted));
    strcpy(admins[adminCount].password, encrypted);
    
    admins[adminCount].isAdmin = 1;
    adminCount++;
    
    // 保存用户信息（管理员和会员）
    if (saveUserData()) {
        printf("管理员注册成功！\n");
        return 1;
    } else {
        printf("管理员注册失败！\n");
        // 回滚添加的管理员
        adminCount--;
        return 0;
    }
}

int loginAdmin(const char* username, const char* password) {
    char decrypted[50];
    
    for (int i = 0; i < adminCount; i++) {
        if (strcmp(admins[i].username, username) == 0) {
            // 解密存储的密码并与输入的密码比较
            decryptPassword(admins[i].password, decrypted, sizeof(decrypted));
            if (strcmp(decrypted, password) == 0) {
                currentAdminIndex = i;
                printf("管理员登录成功！\n");
                return 1;
            }
        }
    }
    printf("用户名或密码错误！\n");
    return 0;
}

int isAdminLoggedIn() {
    return currentAdminIndex != -1;
}

void logoutAdmin() {
    currentAdminIndex = -1;
    printf("管理员已退出登录！\n");
}

// 会员相关函数实现
int addMember(Member* member) {
    // 检查是否已登录管理员
    if (!isAdminLoggedIn()) {
        printf("错误：请先以管理员身份登录！\n");
        return 0;
    }
    
    // 检查是否已存在该会员
    for (int i = 0; i < memberCount; i++) {
        if (strcmp(members[i].cardId, member->cardId) == 0) {
            printf("错误：该卡号已存在！\n");
            return 0;
        }
    }
    
    // 检查是否达到最大会员数量
    if (memberCount >= MAX_MEMBERS) {
        printf("错误：已达到最大会员数量！\n");
        return 0;
    }
    
    // 设置注册时间为当前时间
    time_t now;
    time(&now);
    strftime(member->registerTime, sizeof(member->registerTime), 
             "%Y-%m-%d %H:%M:%S", localtime(&now));
    member->isActive = 1;
    
    // 添加新会员
    members[memberCount] = *member;
    memberCount++;
    
    // 保存用户信息（管理员和会员）
    if (saveUserData()) {
        printf("会员添加成功！\n");
        return 1;
    } else {
        printf("会员添加失败！\n");
        // 回滚添加的会员
        memberCount--;
        return 0;
    }
}

int deleteMember(const char* cardId) {
    // 检查是否已登录管理员
    if (!isAdminLoggedIn()) {
        printf("错误：请先以管理员身份登录！\n");
        return 0;
    }
    
    for (int i = 0; i < memberCount; i++) {
        if (strcmp(members[i].cardId, cardId) == 0 && members[i].isActive) {
            // 标记为无效，而非真正删除
            members[i].isActive = 0;
            
            if (saveUserData()) {
                printf("会员注销成功！\n");
                return 1;
            } else {
                printf("会员注销失败！\n");
                // 回滚操作
                members[i].isActive = 1;
                return 0;
            }
        }
    }
    
    printf("未找到该会员或会员已被注销！\n");
    return 0;
}

int updateMember(const char* cardId, Member* newMember) {
    // 检查是否已登录管理员
    if (!isAdminLoggedIn()) {
        printf("错误：请先以管理员身份登录！\n");
        return 0;
    }
    
    for (int i = 0; i < memberCount; i++) {
        if (strcmp(members[i].cardId, cardId) == 0 && members[i].isActive) {
            // 保留原注册时间和卡号
            char oldRegisterTime[30];
            strcpy(oldRegisterTime, members[i].registerTime);
            
            // 更新会员信息
            strcpy(members[i].userId, newMember->userId);
            strcpy(members[i].name, newMember->name);
            strcpy(members[i].gender, newMember->gender);
            strcpy(members[i].birthday, newMember->birthday);
            strcpy(members[i].phone, newMember->phone);
            members[i].type = newMember->type;
            strcpy(members[i].expiryDate, newMember->expiryDate);
            
            // 恢复保留的信息
            strcpy(members[i].registerTime, oldRegisterTime);
            members[i].isActive = 1;
            
            if (saveUserData()) {
                printf("会员信息更新成功！\n");
                return 1;
            } else {
                printf("会员信息更新失败！\n");
                return 0;
            }
        }
    }
    
    printf("未找到该会员或会员已被注销！\n");
    return 0;
}

Member* findMemberByCardId(const char* cardId) {
    for (int i = 0; i < memberCount; i++) {
        if (strcmp(members[i].cardId, cardId) == 0 && members[i].isActive) {
            return &members[i];
        }
    }
    return NULL;
}

Member* findMemberByUserId(const char* userId) {
    for (int i = 0; i < memberCount; i++) {
        if (strcmp(members[i].userId, userId) == 0 && members[i].isActive) {
            return &members[i];
        }
    }
    return NULL;
}

Member* findMemberByName(const char* name) {
    for (int i = 0; i < memberCount; i++) {
        if (strstr(members[i].name, name) != NULL && members[i].isActive) {
            return &members[i];
        }
    }
    return NULL;
}

Member* findMemberByPhone(const char* phone) {
    for (int i = 0; i < memberCount; i++) {
        if (strcmp(members[i].phone, phone) == 0 && members[i].isActive) {
            return &members[i];
        }
    }
    return NULL;
}

void listAllMembers() {
    // 检查是否已登录管理员
    if (!isAdminLoggedIn()) {
        printf("错误：请先以管理员身份登录！\n");
        return;
    }
    
    if (memberCount == 0) {
        printf("暂无会员信息！\n");
        return;
    }
    
    int activeCount = 0;
    for (int i = 0; i < memberCount; i++) {
        if (members[i].isActive) activeCount++;
    }
    
    if (activeCount == 0) {
        printf("暂无有效会员信息！\n");
        return;
    }
    
    printf("\n=== 所有会员信息 (%d个) ===\n", activeCount);
    printf("%-15s %-10s %-10s %-5s %-15s %-15s %-15s %-10s %-15s\n",
           "卡号", "用户ID", "姓名", "性别", "生日", "手机号", 
           "注册时间", "类型", "有效期");
    
    for (int i = 0; i < memberCount; i++) {
        if (!members[i].isActive) continue;
        
        const char* typeStr;
        switch (members[i].type) {
            case TIME_CARD: typeStr = "次卡"; break;
            case MONTHLY_CARD: typeStr = "月卡"; break;
            case YEARLY_CARD: typeStr = "年卡"; break;
            default: typeStr = "未知";
        }
        
        printf("%-15s %-10s %-10s %-5s %-15s %-15s %-15s %-10s %-15s\n",
               members[i].cardId,
               members[i].userId,
               members[i].name,
               members[i].gender,
               members[i].birthday,
               members[i].phone,
               members[i].registerTime,
               typeStr,
               members[i].expiryDate);
    }
    printf("=====================\n\n");
}

// 入场离场相关函数实现
int memberEnter(const char* cardId) {
    Member* member = findMemberByCardId(cardId);
    if (!member) {
        printf("错误：未找到该会员或会员已被注销！\n");
        return 0;
    }
    
    // 检查会员是否在有效期内
    time_t now;
    time(&now);
    struct tm expiry_tm = {0};
    sscanf(member->expiryDate, "%d-%d-%d", 
           &expiry_tm.tm_year, &expiry_tm.tm_mon, &expiry_tm.tm_mday);
    expiry_tm.tm_year -= 1900;
    expiry_tm.tm_mon -= 1;
    time_t expiry_time = mktime(&expiry_tm);
    
    if (now > expiry_time) {
        printf("错误：会员已过期！\n");
        return 0;
    }
    
    // 检查是否已经在场
    for (int i = 0; i < recordCount; i++) {
        if (strcmp(records[i].cardId, cardId) == 0 && records[i].isIn) {
            printf("错误：该会员已经在场！\n");
            return 0;
        }
    }
    
    // 检查是否达到最大记录数量
    if (recordCount >= MAX_RECORDS) {
        printf("错误：记录已满，无法添加新记录！\n");
        return 0;
    }
    
    // 添加入场记录
    strcpy(records[recordCount].cardId, cardId);
    
    time(&now);
    strftime(records[recordCount].enterTime, sizeof(records[recordCount].enterTime),
             "%Y-%m-%d %H:%M:%S", localtime(&now));
    strcpy(records[recordCount].exitTime, "未离场");
    records[recordCount].isIn = 1;
    
    recordCount++;
    
    if (saveRecords()) {
        printf("会员 %s 入场成功！\n", member->name);
        return 1;
    } else {
        printf("记录保存失败！\n");
        // 回滚添加的记录
        recordCount--;
        return 0;
    }
}

int memberExit(const char* cardId) {
    Member* member = findMemberByCardId(cardId);
    if (!member) {
        printf("错误：未找到该会员或会员已被注销！\n");
        return 0;
    }
    
    // 查找未离场的记录
    for (int i = 0; i < recordCount; i++) {
        if (strcmp(records[i].cardId, cardId) == 0 && records[i].isIn) {
            time_t now;
            time(&now);
            strftime(records[i].exitTime, sizeof(records[i].exitTime),
                     "%Y-%m-%d %H:%M:%S", localtime(&now));
            records[i].isIn = 0;
            
            if (saveRecords()) {
                printf("会员 %s 离场成功！\n", member->name);
                return 1;
            } else {
                printf("记录保存失败！\n");
                // 回滚操作
                records[i].isIn = 1;
                strcpy(records[i].exitTime, "未离场");
                return 0;
            }
        }
    }
    
    printf("错误：未找到该会员的入场记录！\n");
    return 0;
}

void listMemberRecords(const char* cardId) {
    Member* member = findMemberByCardId(cardId);
    if (!member) {
        printf("错误：未找到该会员或会员已被注销！\n");
        return;
    }
    
    int found = 0;
    printf("\n=== %s 的出入场记录 ===\n", member->name);
    printf("%-20s %-20s %-10s\n", "入场时间", "离场时间", "状态");
    
    for (int i = 0; i < recordCount; i++) {
        if (strcmp(records[i].cardId, cardId) == 0) {
            found = 1;
            printf("%-20s %-20s %-10s\n",
                   records[i].enterTime,
                   records[i].exitTime,
                   records[i].isIn ? "在场" : "已离场");
        }
    }
    
    if (!found) {
        printf("暂无记录\n");
    }
    printf("========================\n\n");
}

// 数据存储函数实现 - 合并存储管理员和会员信息
int loadUserData() {
    UserData data;
    FILE* file = fopen("users.dat", "rb");
    if (!file) {
        // 文件不存在，初始化空数据
        adminCount = 0;
        memberCount = 0;
        return 1;
    }
    
    // 读取所有用户数据
    size_t read = fread(&data, sizeof(UserData), 1, file);
    fclose(file);
    
    if (read != 1) {
        printf("错误：用户数据文件损坏！\n");
        return 0;
    }
    
    // 复制管理员数据
    adminCount = data.adminCount;
    if (adminCount > MAX_ADMINS) {
        adminCount = MAX_ADMINS;
    }
    memcpy(admins, data.admins, adminCount * sizeof(Admin));
    
    // 复制会员数据
    memberCount = data.memberCount;
    if (memberCount > MAX_MEMBERS) {
        memberCount = MAX_MEMBERS;
    }
    memcpy(members, data.members, memberCount * sizeof(Member));
    
    return 1;
}

int saveUserData() {
    UserData data;
    
    // 填充数据结构
    data.adminCount = adminCount;
    memcpy(data.admins, admins, adminCount * sizeof(Admin));
    
    data.memberCount = memberCount;
    memcpy(data.members, members, memberCount * sizeof(Member));
    
    // 写入文件
    FILE* file = fopen("users.dat", "wb");
    if (!file) {
        printf("错误：无法打开用户数据文件！\n");
        return 0;
    }
    
    size_t written = fwrite(&data, sizeof(UserData), 1, file);
    fclose(file);
    
    if (written != 1) {
        printf("错误：用户数据保存失败！\n");
        return 0;
    }
    
    return 1;
}

int loadRecords() {
    FILE* file = fopen("records.dat", "rb");
    if (!file) {
        // 文件不存在，初始化空数据
        recordCount = 0;
        return 1;
    }
    
    size_t read = fread(&recordCount, sizeof(int), 1, file);
    if (read != 1) {
        printf("错误：记录数据文件损坏！\n");
        fclose(file);
        return 0;
    }
    
    if (recordCount > MAX_RECORDS) {
        recordCount = MAX_RECORDS;
    }
    
    read = fread(records, sizeof(Record), recordCount, file);
    fclose(file);
    
    if (read != (size_t)recordCount) {
        printf("错误：记录数据文件损坏！\n");
        recordCount = 0;
        return 0;
    }
    
    return 1;
}

int saveRecords() {
    FILE* file = fopen("records.dat", "wb");
    if (!file) {
        printf("错误：无法打开记录数据文件！\n");
        return 0;
    }
    
    size_t written = fwrite(&recordCount, sizeof(int), 1, file);
    if (written != 1) {
        printf("错误：记录数据保存失败！\n");
        fclose(file);
        return 0;
    }
    
    written = fwrite(records, sizeof(Record), recordCount, file);
    fclose(file);
    
    if (written != (size_t)recordCount) {
        printf("错误：记录数据保存失败！\n");
        return 0;
    }
    
    return 1;
}
