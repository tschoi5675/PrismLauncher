#include "WebBridge.h"
#include "Application.h"
#include "InstanceList.h"
#include "minecraft/MinecraftInstance.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include "minecraft/PackProfile.h"
#include "modplatform/ModIndex.h"
#include "LaunchController.h"

#include "ui/ClouMainWindow.h"

WebBridge::WebBridge(ClouMainWindow *parent) : QObject(parent), m_mainWindow(parent)
{
}

QString WebBridge::getInstances()
{
        auto instanceList = APPLICATION->instances();
    QJsonArray instanceArray;

    for (int i = 0; i < instanceList->count(); ++i)
    {
        auto inst = instanceList->at(i);
        auto mcInst = std::dynamic_pointer_cast<MinecraftInstance>(inst);
        if (mcInst)
        {
            QJsonObject instanceObj;
            instanceObj["id"] = mcInst->id();
            instanceObj["name"] = mcInst->name();
            instanceObj["version"] = mcInst->getStatusbarDescription();
                        auto profile = mcInst->getPackProfile();
            auto loaders = profile->getModLoadersList();
            if (!loaders.isEmpty()) {
                instanceObj["loader"] = ModPlatform::getModLoaderAsString(loaders.first());
            } else {
                instanceObj["loader"] = "Vanilla";
            }
            instanceArray.append(instanceObj);
        }
    }

    QJsonDocument doc(instanceArray);
    return doc.toJson(QJsonDocument::Compact);
}

void WebBridge::launchInstance(const QString &instanceId)
{
    auto instance = APPLICATION->instances()->getInstanceById(instanceId);
    if (instance)
    {
        APPLICATION->launch(instance);
    }
}
