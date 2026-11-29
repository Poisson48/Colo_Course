#pragma once

#include <QString>

namespace app {

// Pont vers les services natifs (Android : org.colocourse.app.Platform via JNI).
// Chaque fonction est un no-op renvoyant false hors Android, l'appelant fournit
// alors un repli desktop.

// Prépare le canal de notification et demande POST_NOTIFICATIONS (Android 13+).
// À appeler une fois au démarrage.
void initNotifications();

// Demande la permission CAMERA à l'activité Android. Le chemin QPermission de Qt
// 6.8 ne déclenche pas le dialogue système : on passe par l'API Java de l'activité,
// comme POST_NOTIFICATIONS. Le résultat n'est pas remonté — l'appelant relit l'état
// (Permissions::refreshCamera). No-op hors Android.
void platformRequestCameraPermission();

// Ouvre l'écran Android des réglages de l'app : seul recours après un refus
// définitif (« ne plus demander »). No-op hors Android.
void platformOpenAppSettings();

// Publie le battement de cœur de l'app Qt (vivante + horodatage). Le job de synchro
// différée s'en sert pour savoir s'il peut simplement diffuser un broadcast ou s'il
// doit démarrer le service Qt court. No-op hors Android.
void platformSetAppAlive(bool alive);

// Notification système native. whenMs > 0 → horodatage affiché (heure de modif).
// false → l'appelant retombe sur QSystemTrayIcon.
bool platformNotify(const QString& title, const QString& body, qint64 whenMs = 0);

// Feuille de partage native (ACTION_SEND). false → l'appelant copie le texte.
bool platformShare(const QString& text);

// Installe un APK déjà téléchargé (PackageInstaller). Android affiche sa propre
// demande de confirmation ; l'app n'installe rien dans le dos de l'utilisateur.
// false hors Android, ou si la session d'installation n'a pas pu s'ouvrir.
bool platformInstallApk(const QString& apkPath);

// Vibration courte : confirmer un cochage sans avoir à regarder l'écran.
void platformVibrate(int ms);

// Empêche l'écran de s'éteindre (mode Courses : on tient le téléphone d'une main,
// dans un rayon, sans le toucher pendant des minutes).
void platformKeepScreenOn(bool on);

// Android : veille ntfy pour notifications push app fermée. baseUrl vide = arrêt.
void platformConfigurePush(const QString &baseUrl, const QStringList &topics,
                           const QString &deviceId);

// Android : mode de notifications "off", "deferred" (JobScheduler) ou
// "immediate" (pas encore implémenté). intervalMinutes = 15/30/60.
void platformConfigureNotifications(const QString &mode, const QString &provider,
                                    int intervalMinutes, const QString &baseUrl,
                                    const QStringList &topics,
                                    const QString &deviceId);

// Android : FCM réellement disponible (Play Services + Firebase initialisé).
bool platformFcmAvailable();
bool platformUnifiedPushAvailable();
bool platformRegisterUnifiedPush();

// Android : notifier ou non, et son/vibration/visuel.
void platformSetNotificationPreferences(const QString &alert, const QString &signal);

} // namespace app
