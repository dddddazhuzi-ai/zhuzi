#ifndef APPPATHS_H
#define APPPATHS_H

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QString>

// ============================================================
// 跨平台数据文件路径解析
// 问题背景：Qt Creator 影子构建时，exe 在 build/ 目录下，
//           图片/wav/cfg 在项目源码目录下，两者完全分离。
// 解决方案：                ↓↓↓ 编译期宏（见 13.pro）
// ============================================================
inline QString resolveDataPath(const QString& relativePath)
{
    QString path;

    // 1. 可执行文件所在目录（部署/发布用）
    path = QCoreApplication::applicationDirPath() + "/" + relativePath;
    if (QFile::exists(path)) return path;

    // 2. 当前工作目录
    path = QDir::currentPath() + "/" + relativePath;
    if (QFile::exists(path)) return path;

    // 3. 从 exe 目录逐级向上查找（最多 5 层）
    //    覆盖 build/debug → build → 项目根 这种嵌套
    QDir dir = QCoreApplication::applicationDirPath();
    for (int i = 0; i < 5; i++) {
        if (!dir.cdUp()) break;
        path = dir.absolutePath() + "/" + relativePath;
        if (QFile::exists(path)) return path;
    }

    // 4. 从当前工作目录逐级向上查找
    dir = QDir::currentPath();
    for (int i = 0; i < 5; i++) {
        if (!dir.cdUp()) break;
        path = dir.absolutePath() + "/" + relativePath;
        if (QFile::exists(path)) return path;
    }

    // 5. 编译期宏：Qt Creator 影子构建的最后保障
    //    13.pro 中：DEFINES += SOURCE_DIR=\\\"$$PWD\\\"
#ifdef SOURCE_DIR
    path = QString::fromLatin1(SOURCE_DIR) + "/" + relativePath;
    if (QFile::exists(path)) return path;
#endif

    // 6. 兜底：返回 exe 同级路径（即使不存在也不崩）
    return QCoreApplication::applicationDirPath() + "/" + relativePath;
}

#endif // APPPATHS_H
