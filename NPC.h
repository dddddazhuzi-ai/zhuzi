#ifndef NPC_H
#define NPC_H

#include "Character.h"
#include <QVector>
#include <QString>

// ============================================================
// NPC — 非玩家角色
// 职责：好感度系统、多段对话、商店标记、配置文件加载
// ============================================================
class NPC : public Character {
public:
    // ---------- 构造 ----------
    NPC();

    // 完整构造
    // @param dialogs  3 段对话文本
    // @param shop     商品 ID 列表（空 = 无商店）
    NPC(const QString& name, const QString& faction, int affinity,
        const QString& location,
        int hp, int mp, int strength, int agility, int magic,
        const QVector<QString>& dialogs = {},
        const QVector<QString>& shop    = {});

    // ---------- 基本查询 ----------
    void    onTurn() override {}               // NPC 无主动回合
    QString getLocation() const { return m_location; }
    QString getFaction()  const { return m_faction;  }

    // ---------- 好感度 ----------
    int  getAffinity()          const { return m_affinity; }
    void setAffinity(int value)       { m_affinity = value; }

    // ---------- 对话系统 ----------
    // 获取第 index 段对话（0~2）
    QString getDialogue(int index) const;

    // 根据好感度返回对应态度台词
    //   >= 50 → 友好
    //   >= 0  → 中立
    //   <  0  → 敌对
    QString talk() const;

    // 根据世界状态返回 NPC 反应（revenge / darkness / redemption）
    QString react(const QString& worldState) const;

    // ---------- 商店 ----------
    bool hasShop() const { return !m_shopItems.isEmpty(); }
    const QVector<QString>& getShopItems() const { return m_shopItems; }

    // ---------- 静态工厂 ----------
    // 从配置文件加载全部 NPC
    // 格式：名字|阵营|好感度|位置|HP|MP|力|敏|魔|对话1|对话2|对话3|[商品ID列表]
    static QVector<NPC> loadFromConfig(const QString& path);

private:
    QString m_faction;                // 所属阵营
    int     m_affinity;               // 好感度（影响对话和入队）
    QString m_location;               // 所在场景 ID

    QVector<QString> m_dialogueTexts; // 三段对话文本
    QVector<QString> m_shopItems;     // 商品 ID 列表
};

#endif // NPC_H
