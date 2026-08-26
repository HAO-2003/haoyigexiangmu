#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "user_management.h"

// 清屏函数
void clearScreen() {
    system("clear");  // Linux系统清屏命令
}

// 显示主菜单
void showMainMenu() {
    printf("\n===== 会员信息管理系统 =====\n");
    printf("1. 管理员登录\n");
    printf("2. 管理员注册\n");
    printf("3. 会员自助服务\n");
    printf("4. 会员入场\n");
    printf("5. 会员离场\n");
    printf("0. 退出系统\n");
    printf("===========================\n");
    printf("请输入操作编号: ");
}

// 显示管理员菜单
void showAdminMenu() {
    printf("\n===== 管理员操作菜单 =====\n");
    printf("1. 新增会员\n");
    printf("2. 注销会员\n");
    printf("3. 修改会员信息\n");
    printf("4. 查看会员信息\n");
    printf("5. 列出所有会员\n");
    printf("6. 查看会员出入记录\n");
    printf("0. 返回上一级\n");
    printf("==========================\n");
    printf("请输入操作编号: ");
}

// 显示会员自助菜单
void showMemberMenu() {
    printf("\n===== 会员自助服务 =====\n");
    printf("1. 查看个人信息\n");
    printf("0. 返回上一级\n");
    printf("========================\n");
    printf("请输入操作编号: ");
}

// 安全输入字符串函数
void safeInput(char *buffer, int size, const char *prompt) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        // 处理输入错误或EOF
        buffer[0] = '\0';
        return;
    }
    
    // 移除换行符
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len-1] == '\n') {
        buffer[len-1] = '\0';
    } else {
        // 输入过长，清空输入缓冲区
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
    }
}

// 验证日期格式 (YYYY-MM-DD)
int validateDate(const char *date) {
    if (strlen(date) != 10) return 0;
    if (date[4] != '-' || date[7] != '-') return 0;
    
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit(date[i])) return 0;
    }
    
    // 简单验证月份和日期范围
    int year, month, day;
    sscanf(date, "%d-%d-%d", &year, &month, &day);
    
    if (month < 1 || month > 12) return 0;
    if (day < 1 || day > 31) return 0;
    
    return 1;
}

// 验证手机号格式
int validatePhone(const char *phone) {
    if (strlen(phone) != 11) return 0;
    
    for (int i = 0; i < 11; i++) {
        if (!isdigit(phone[i])) return 0;
    }
    
    return 1;
}

// 验证卡号格式
int validateCardId(const char *cardId) {
    if (strlen(cardId) != 10) return 0;
    
    for (int i = 0; i < 10; i++) {
        if (!isdigit(cardId[i])) return 0;
    }
    
    return 1;
}

// 验证用户ID格式
int validateUserId(const char *userId) {
    if (strlen(userId) < 4 || strlen(userId) > 15) return 0;
    
    for (int i = 0; userId[i] != '\0'; i++) {
        if (!isalnum(userId[i]) && userId[i] != '_') return 0;
    }
    
    return 1;
}

// 验证性别格式
int validateGender(const char *gender) {
    return strcmp(gender, "男") == 0 || strcmp(gender, "女") == 0;
}

// 输入会员信息
int inputMemberInfo(Member *member, int isNew) {
    char input[50];
    
    // 输入卡号 (如果是新会员)
    if (isNew) {
        do {
            safeInput(input, sizeof(input), "请输入卡号(10位数字): ");
            if (!validateCardId(input)) {
                printf("错误：卡号必须是10位数字！\n");
                continue;
            }
            
            if (findMemberByCardId(input) != NULL) {
                printf("错误：该卡号已存在！\n");
                continue;
            }
            
            strcpy(member->cardId, input);
            break;
        } while (1);
    }
    
    // 输入用户ID
    do {
        safeInput(input, sizeof(input), "请输入用户ID(4-15位字母数字): ");
        if (!validateUserId(input)) {
            printf("错误：用户ID必须是4-15位字母数字或下划线！\n");
            continue;
        }
        strcpy(member->userId, input);
        break;
    } while (1);
    
    // 输入姓名
    safeInput(member->name, sizeof(member->name), "请输入姓名: ");
    
    // 输入性别
    do {
        safeInput(input, sizeof(input), "请输入性别(男/女): ");
        if (!validateGender(input)) {
            printf("错误：性别必须是'男'或'女'！\n");
            continue;
        }
        strcpy(member->gender, input);
        break;
    } while (1);
    
    // 输入生日
    do {
        safeInput(input, sizeof(input), "请输入生日(YYYY-MM-DD): ");
        if (!validateDate(input)) {
            printf("错误：日期格式必须是YYYY-MM-DD！\n");
            continue;
        }
        strcpy(member->birthday, input);
        break;
    } while (1);
    
    // 输入手机号
    do {
        safeInput(input, sizeof(input), "请输入手机号(11位数字): ");
        if (!validatePhone(input)) {
            printf("错误：手机号必须是11位数字！\n");
            continue;
        }
        strcpy(member->phone, input);
        break;
    } while (1);
    
    // 菜单使用 1-3，CardType 枚举使用 0-2
    do {
        int typeChoice;
        printf("请输入会员类型(1-次卡, 2-月卡, 3-年卡): ");
        if (scanf("%d", &typeChoice) != 1) {
            printf("错误：请输入有效的数字！\n");
            // 清空输入缓冲区
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        
        if (!cardTypeFromMenuChoice(typeChoice, &member->type)) {
            printf("错误：会员类型必须是1-3之间的数字！\n");
            continue;
        }
        
        // 清空输入缓冲区
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        break;
    } while (1);
    
    // 输入有效期
    do {
        safeInput(input, sizeof(input), "请输入有效期(YYYY-MM-DD): ");
        if (!validateDate(input)) {
            printf("错误：日期格式必须是YYYY-MM-DD！\n");
            continue;
        }
        strcpy(member->expiryDate, input);
        break;
    } while (1);
    
    return 1;
}

// 管理员操作处理
void handleAdminOperations() {
    int choice;
    char cardId[20], userId[20], name[20], phone[20];
    Member member;
    
    do {
        clearScreen();
        showAdminMenu();
        
        if (scanf("%d", &choice) != 1) {
            printf("错误：请输入有效的数字！\n");
            // 清空输入缓冲区
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("按任意键继续...");
            getchar();
            continue;
        }
        
        getchar(); // 吸收换行符
        
        switch(choice) {
            case 1: // 新增会员
                clearScreen();
                printf("===== 新增会员 =====\n");
                
                if (!inputMemberInfo(&member, 1)) {
                    printf("会员信息输入失败！\n");
                    break;
                }
                
                if (addMember(&member)) {
                    printf("会员添加成功！\n");
                } else {
                    printf("会员添加失败！\n");
                }
                
                printf("按任意键继续...");
                getchar();
                break;
                
            case 2: // 注销会员
                clearScreen();
                printf("===== 注销会员 =====\n");
                
                do {
                    safeInput(cardId, sizeof(cardId), "请输入要注销的会员卡号: ");
                    if (!validateCardId(cardId)) {
                        printf("错误：卡号必须是10位数字！\n");
                        continue;
                    }
                    break;
                } while (1);
                
                if (deleteMember(cardId)) {
                    printf("会员注销成功！\n");
                } else {
                    printf("会员注销失败！\n");
                }
                
                printf("按任意键继续...");
                getchar();
                break;
                
            case 3: // 修改会员信息
                clearScreen();
                printf("===== 修改会员信息 =====\n");
                
                do {
                    safeInput(cardId, sizeof(cardId), "请输入要修改的会员卡号: ");
                    if (!validateCardId(cardId)) {
                        printf("错误：卡号必须是10位数字！\n");
                        continue;
                    }
                    
                    if (findMemberByCardId(cardId) == NULL) {
                        printf("错误：未找到该会员！\n");
                        continue;
                    }
                    break;
                } while (1);
                
                if (!inputMemberInfo(&member, 0)) {
                    printf("会员信息输入失败！\n");
                    break;
                }
                
                if (updateMember(cardId, &member)) {
                    printf("会员信息更新成功！\n");
                } else {
                    printf("会员信息更新失败！\n");
                }
                
                printf("按任意键继续...");
                getchar();
                break;
                
            case 4: // 查看会员信息
                clearScreen();
                printf("===== 查看会员信息 =====\n");
                printf("1. 按卡号查询\n");
                printf("2. 按用户ID查询\n");
                printf("3. 按姓名查询\n");
                printf("4. 按手机号查询\n");
                printf("请选择查询方式: ");
                
                int searchType;
                if (scanf("%d", &searchType) != 1) {
                    printf("错误：请输入有效的数字！\n");
                    // 清空输入缓冲区
                    int c;
                    while ((c = getchar()) != '\n' && c != EOF);
                    printf("按任意键继续...");
                    getchar();
                    break;
                }
                
                getchar(); // 吸收换行符
                
                Member* foundMember = NULL;
                switch(searchType) {
                    case 1:
                        do {
                            safeInput(cardId, sizeof(cardId), "请输入卡号: ");
                            if (!validateCardId(cardId)) {
                                printf("错误：卡号必须是10位数字！\n");
                                continue;
                            }
                            foundMember = findMemberByCardId(cardId);
                            break;
                        } while (1);
                        break;
                    case 2:
                        do {
                            safeInput(userId, sizeof(userId), "请输入用户ID: ");
                            if (!validateUserId(userId)) {
                                printf("错误：用户ID必须是4-15位字母数字或下划线！\n");
                                continue;
                            }
                            foundMember = findMemberByUserId(userId);
                            break;
                        } while (1);
                        break;
                    case 3:
                        safeInput(name, sizeof(name), "请输入姓名: ");
                        foundMember = findMemberByName(name);
                        break;
                    case 4:
                        do {
                            safeInput(phone, sizeof(phone), "请输入手机号: ");
                            if (!validatePhone(phone)) {
                                printf("错误：手机号必须是11位数字！\n");
                                continue;//计数
                            }
                            foundMember = findMemberByPhone(phone);
                            break;
                        } while (1);
                        break;
                    default:
                        printf("无效的查询方式！\n");
                }
                
                if (foundMember) {
                    printf("\n===== 会员信息 =====\n");
                    printf("卡号: %s\n", foundMember->cardId);//对应函数
                    printf("用户ID: %s\n", foundMember->userId);
                    printf("姓名: %s\n", foundMember->name);
                    printf("性别: %s\n", foundMember->gender);
                    printf("生日: %s\n", foundMember->birthday);
                    printf("手机号: %s\n", foundMember->phone);
                    printf("注册时间: %s\n", foundMember->registerTime);
                    
                    const char* typeStr;
                    switch(foundMember->type) {
                        case TIME_CARD: typeStr = "次卡"; break;
                        case MONTHLY_CARD: typeStr = "月卡"; break;
                        case YEARLY_CARD: typeStr = "年卡"; break;
                        default: typeStr = "未知";
                    }
                    printf("会员类型: %s\n", typeStr);
                    printf("有效期: %s\n", foundMember->expiryDate);
                    printf("状态: %s\n", foundMember->isActive ? "正常" : "已注销");
                } else {
                    printf("未找到该会员！\n");
                }
                
                printf("按任意键继续...");
                getchar();
                break;
                
            case 5: // 列出所有会员
                clearScreen();
                listAllMembers();
                printf("按任意键继续...");
                getchar();
                break;
                
            case 6: // 查看会员出入记录
                clearScreen();
                printf("===== 查看会员出入记录 =====\n");
                
                do {
                    safeInput(cardId, sizeof(cardId), "请输入会员卡号: ");
                    if (!validateCardId(cardId)) {
                        printf("错误：卡号必须是10位数字！\n");
                        continue;
                    }
                    break;
                    if (findMemberByCardId(cardId) == NULL) {
                        printf("错误：未找到该会员！\n");
                        continue;
                        break;
                    }
                    break;
                } while (1);
                
                listMemberRecords(cardId);
                printf("按任意键继续...");
                getchar();
                break;
                
            case 0: // 返回上一级
                clearScreen();
                printf("返回主菜单...\n");
                break;
                
            default:
                printf("无效的操作编号，请重新输入！\n");
                printf("按任意键继续...");
                getchar();
        }
    } while (choice != 0);
}

// 会员自助服务处理
void handleMemberOperations() {
    int choice;
    char cardId[20];
    
    do {
        clearScreen();
        showMemberMenu();
        
        if (scanf("%d", &choice) != 1) {
            printf("错误：请输入有效的数字！\n");
            // 清空输入缓冲区
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("按任意键继续...");
            getchar();
            continue;
        }
        
        getchar(); // 吸收换行符
        
        switch(choice) {
            case 1: // 查看个人信息
                clearScreen();
                printf("===== 查看个人信息 =====\n");
                
                do {
                    safeInput(cardId, sizeof(cardId), "请刷卡(输入卡号): ");
                    if (!validateCardId(cardId)) {
                        printf("错误：卡号必须是10位数字！\n");
                        continue;
                    }
                    break;
                } while (1);
                
                Member* member = findMemberByCardId(cardId);
                if (member) {
                    printf("\n===== 个人信息 =====\n");
                    printf("卡号: %s\n", member->cardId);
                    printf("用户ID: %s\n", member->userId);
                    printf("姓名: %s\n", member->name);
                    printf("性别: %s\n", member->gender);
                    printf("生日: %s\n", member->birthday);
                    printf("手机号: %s\n", member->phone);
                    printf("注册时间: %s\n", member->registerTime);
                    
                    const char* typeStr;
                    switch(member->type) {
                        case TIME_CARD: typeStr = "次卡"; break;
                        case MONTHLY_CARD: typeStr = "月卡"; break;
                        case YEARLY_CARD: typeStr = "年卡"; break;
                        default: typeStr = "未知";
                    }
                    printf("会员类型: %s\n", typeStr);
                    printf("有效期: %s\n", member->expiryDate);
                } else {
                    printf("未找到该会员信息！\n");
                }
                
                printf("按任意键继续...");
                getchar();
                break;
                
            case 0: // 返回上一级
                clearScreen();
                printf("返回主菜单...\n");
                break;
                
            default:
                printf("无效的操作编号，请重新输入！\n");
                printf("按任意键继续...");
                getchar();
        }
    } while (choice != 0);
}

// 主函数
int main() {
    int choice;
    char username[20], password[20];
    
    // 加载数据
    if (!loadUserData()) {
        printf("警告：用户数据加载失败，系统将以空数据启动！\n");
        printf("按任意键继续...");
        getchar();
    }
    
    if (!loadRecords()) {
        printf("警告：记录数据加载失败，系统将以空记录启动！\n");
        printf("按任意键继续...");
        getchar();
    }
    
    do {
        clearScreen(); // 每次显示主菜单前清屏
        showMainMenu();
        
        if (scanf("%d", &choice) != 1) {
            printf("错误：请输入有效的数字！\n");
            // 清空输入缓冲区
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("按任意键继续...");
            getchar();
            continue;
        }
        
        getchar(); // 吸收换行符
        
        switch(choice) {
            case 1: // 管理员登录
                clearScreen();
                printf("===== 管理员登录 =====\n");
                
                safeInput(username, sizeof(username), "请输入用户名: ");
                safeInput(password, sizeof(password), "请输入密码: ");
                
                if (loginAdmin(username, password)) {
                    printf("登录成功！\n");
                    printf("按任意键继续...");
                    getchar();
                    handleAdminOperations();
                    logoutAdmin();
                } else {
                    printf("登录失败！\n");
                    printf("按任意键继续...");
                    getchar();
                }
                break;
                
            case 2: // 管理员注册
                clearScreen();
                printf("===== 管理员注册 =====\n");
                
                do {
                    safeInput(username, sizeof(username), "请输入用户名(4-15位字母数字): ");
                    if (!validateUserId(username)) {
                        printf("错误：用户名必须是4-15位字母数字或下划线！\n");
                        continue;
                    }
                    break;
                } while (1);
                
                safeInput(password, sizeof(password), "请输入密码: ");
                
                if (registerAdmin(username, password)) {
                    printf("管理员注册成功！\n");
                } else {
                    printf("管理员注册失败！\n");
                }
                
                printf("按任意键继续...");
                getchar();
                break;
                
            case 3: // 会员自助服务
                handleMemberOperations();
                break;
                
            case 4: // 会员入场
                clearScreen();
                printf("===== 会员入场 =====\n");
                
                do {
                    safeInput(username, sizeof(username), "请刷卡(输入卡号): ");
                    if (!validateCardId(username)) {
                        printf("错误：卡号必须是10位数字！\n");
                        continue;
                    }
                    break;
                } while (1);
                
                if (memberEnter(username)) {
                    printf("会员入场成功！\n");
                } else {
                    printf("会员入场失败！\n");
                }
                
                printf("按任意键继续...");
                getchar();
                break;
                
            case 5: // 会员离场
                clearScreen();
                printf("===== 会员离场 =====\n");
                
                do {
                    safeInput(username, sizeof(username), "请刷卡(输入卡号): ");
                    if (!validateCardId(username)) {
                        printf("错误：卡号必须是10位数字！\n");
                        continue;
                    }
                    break;
                } while (1);
                
                if (memberExit(username)) {
                    printf("会员离场成功！\n");
                } else {
                    printf("会员离场失败！\n");
                }
                
                printf("按任意键继续...");
                getchar();
                break;
                
            case 0: // 退出系统
                clearScreen();
                printf("正在保存数据...\n");
                
                if (saveUserData()) {
                    printf("用户数据保存成功！\n");
                } else {
                    printf("警告：用户数据保存失败！\n");
                }
                
                if (saveRecords()) {
                    printf("记录数据保存成功！\n");
                } else {
                    printf("警告：记录数据保存失败！\n");
                }
                
                printf("感谢使用会员信息管理系统，再见！\n");
                break;
                
            default:
                printf("无效的操作编号，请重新输入！\n");
                printf("按任意键继续...");
                getchar();
        }
    } while (choice != 0);
    
    return 0;
}
