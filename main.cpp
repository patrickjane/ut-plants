#include <clocale>
#include <libintl.h>

#include <QCoreApplication>
#include <QFile>
#include <QGuiApplication>
#include <QQuickView>
#include <QString>
#include <QUrl>

#include "src/plantsimageprovider.hpp"
#include "src/plantsmodel.hpp"

int main(int argc, char* argv[])
{
   QCoreApplication::setOrganizationName("plants.s710");
   QCoreApplication::setApplicationName("plants.s710");

   QGuiApplication* app = new QGuiApplication(argc, (char**)argv);
   app->setApplicationName("plants.s710");

   // The QML toolkit selects its own domain. Use the same catalog from C++.
   const QByteArray localeDir = QFile::encodeName(QCoreApplication::applicationDirPath()
                                                 + QStringLiteral("/share/locale"));
   std::setlocale(LC_MESSAGES, "");
   bindtextdomain("plants.s710", localeDir.constData());
   bind_textdomain_codeset("plants.s710", "UTF-8");
   textdomain("plants.s710");

   qmlRegisterType<plants::PlantsModel>("PlantsModel", 1, 0, "PlantsModel");

   QQuickView* view = new QQuickView();
   QQmlEngine* engine = view->engine();
   engine->addImageProvider(QLatin1String("plants"), new plants::PlantsImageProvider());

   view->setSource(QUrl("qrc:/Main.qml"));
   view->setResizeMode(QQuickView::SizeRootObjectToView);
   view->show();

   return app->exec();
}
