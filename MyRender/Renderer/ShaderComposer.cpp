#include "ShaderComposer.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QSet>
#include <QDebug>

bool ShaderComposer::readFile(const QString& path, QByteArray& data)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Cannot read shader:" << path << file.errorString();
        return false;
    }
    data = file.readAll();
    if (file.error() != QFileDevice::NoError || data.trimmed().isEmpty()) {
        qWarning() << "Unreadable or empty shader:" << path << file.errorString();
        return false;
    }
    return true;
}

bool ShaderComposer::compose(const QString& shaderDirectory,
                             const QStringList& modules,
                             QByteArray& vertex, QByteArray& fragment)
{
    const QDir dir(shaderDirectory);
    if (!readFile(dir.filePath("Base.vert"), vertex) ||
        !readFile(dir.filePath("Base.frag"), fragment)) return false;

    QByteArray definitions, calls;
    QSet<QString> names;
    const QRegularExpression identifier("^[A-Za-z][A-Za-z0-9_]*$");
    for (const QString& path : modules) {
        const QString name = QFileInfo(path).completeBaseName();
        if (!identifier.match(name).hasMatch() || names.contains(name)) {
            qWarning() << "Invalid or duplicate module name:" << path;
            return false;
        }
        names.insert(name);
        QByteArray code;
        if (!readFile(path, code)) return false;
        definitions += "\n// Module: " + name.toUtf8() + "\n" + code + "\n";
        calls += "    apply_" + name.toUtf8() + "(color);\n";
    }
    if (fragment.count("/* MODULE_DEFINITIONS */") != 1 ||
        fragment.count("/* MODULE_CALLS */") != 1) {
        qWarning() << "Base.frag must contain exactly one of each module marker";
        return false;
    }
    // Replace call marker first so module source is never interpreted as a template.
    fragment.replace("/* MODULE_CALLS */", calls);
    fragment.replace("/* MODULE_DEFINITIONS */", definitions);
    return true;
}
