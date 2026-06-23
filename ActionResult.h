#ifndef ACTIONRESULT_H
#define ACTIONRESULT_H

#include <QString>

// ============================================================
// 行动结果 — 统一战斗反馈格式
// ============================================================
struct ActionResult {
    bool    success = true;   // 行动是否成功
    QString message;          // 反馈文字（给玩家看）
};

#endif // ACTIONRESULT_H
