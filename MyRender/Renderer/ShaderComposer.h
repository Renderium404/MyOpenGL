#pragma once
#include <QStringList>
#include <QByteArray>

class ShaderComposer
{
public:
    static bool compose(const QString& shaderDirectory,
                        const QStringList& modules,
                        QByteArray& vertex, QByteArray& fragment);
private:
    static bool readFile(const QString& path, QByteArray& data);
};
