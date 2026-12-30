#ifndef MUSIC_H
#define MUSIC_H
#include <QSoundEffect>
#include <QUrl>

class Music: public QSoundEffect
{
public:
    Music();
    QSoundEffect * bgMusic = new QSoundEffect(this);
    QSoundEffect * bombMusic = new QSoundEffect(this);
    QSoundEffect * bossMusic = new QSoundEffect(this);
    QSoundEffect * menuMusic = new QSoundEffect(this);
    QSoundEffect * shootMusic = new QSoundEffect(this);
    QSoundEffect * selectMusic = new QSoundEffect(this);

    // Qt 内置资源必须使用 qrc: 协议，fromLocalFile 会把 :/ 当成磁盘路径
    QUrl bg = QUrl(QStringLiteral("qrc:/new/res/bg.wav"));
    QUrl bomb = QUrl(QStringLiteral("qrc:/new/res/bomb.wav"));
    QUrl boss = QUrl(QStringLiteral("qrc:/new/res/boss.wav"));
    QUrl menu = QUrl(QStringLiteral("qrc:/new/res/menu.wav"));
    QUrl shoot = QUrl(QStringLiteral("qrc:/new/res/shoot.wav"));
    QUrl select = QUrl(QStringLiteral("qrc:/new/res/select.wav"));

    float bgv=0.5;
    float bossv=0.8;
    float menuv=0.8;

    void playbackMusic(QSoundEffect * music,float volume);
    void stopMusic(QSoundEffect * music);
    void playbombEffect();
    void playshootEffect();
    void playselectEffect();


};

#endif // MUSIC_H
