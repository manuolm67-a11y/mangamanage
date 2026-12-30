// Interface Qt : banniere, mangas qui defilent, musique, Noel
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QInputDialog>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMessageBox>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollBar>
#include <QtWidgets/QSlider>
#include <QtWidgets/QStyledItemDelegate>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QVBoxLayout>
#include <QtCore/QPropertyAnimation>
#include <QtCore/QRandomGenerator>
#include <QtCore/QTimer>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QUrl>
#include <QtGui/QDesktopServices>
#include <QtGui/QPainter>
#include <QtGui/QPainterPath>
#include <algorithm>
#include <fstream>
#include <functional>
#include <map>
#include <vector>
#include "Bibliotheque.h"
#include "Crud.h"
#include "GestionAudio.h"
#include "Media.h"
#include "ui_fenetre.h"

// Le menu console utilise ces fonctions, pas la fenetre
int lireId(const std::string&) { return -1; }
std::string lireTitre(const std::string&) { return ""; }
double lireScore(const std::string&) { return 0; }

static QString qt(const std::string& s) {
    return QString::fromStdString(s);
}

// ---------- Les couleurs ----------
static const char* style = R"(
    QMainWindow, QDialog, QMessageBox, QInputDialog,
    QWidget#page, QScrollArea { background: #111114; border: none; }
    QWidget#barre { background: #08080a; border-bottom: 2px solid #d4af37; }
    QLabel { color: #f2f2f2; font-size: 12px; }
    QLabel#logo { color: #ff3b47; font-size: 14px;
                  font-weight: bold; padding-right: 10px; }
    QLabel#titreResultats, QLabel#titreGenres {
        font-size: 15px; font-weight: bold; }
    QPushButton {
        color: #eeeeee; background: transparent; border: none;
        padding: 6px 10px; font-size: 12px; }
    QPushButton:hover { color: #ffd76a; }
    QPushButton::menu-indicator { width: 0px; }
    QPushButton#play {
        background: #e50914; color: white; font-weight: bold;
        border-radius: 8px; padding: 8px 18px; }
    QPushButton#rond, QDialog QPushButton {
        border: 1px solid #bbbbbb; border-radius: 12px;
        padding: 6px 14px; }
    QPushButton#genre:checked {
        color: #ff3b47; border-bottom: 2px solid #ff3b47; }
    QLineEdit {
        background: #1d1d22; color: white; font-size: 12px;
        border: 1px solid #55555f; border-radius: 14px;
        padding: 5px 12px; }
    QListWidget {
        background: transparent; color: #f2f2f2; border: none;
        font-size: 11px; outline: none; }
    QListWidget::item { border-radius: 8px; padding-top: 4px; }
    QListWidget::item:hover { background: #2a2a32; }
    QListWidget::item:selected {
        background: #3b1016; color: white; }
    QTextBrowser {
        background: #18181c; color: white; border: none;
        font-size: 14px; }
    QMenu { background: #1d1d22; color: white; font-size: 12px; }
    QMenu::item:selected { background: #b3121d; }
    QScrollBar:vertical { background: transparent; width: 8px; }
    QScrollBar::handle { background: #44444e; border-radius: 4px; }
    QScrollBar::add-line, QScrollBar::sub-line { height: 0px; }
)";

// ---------- La banniere avec la neige ----------
class Banniere : public QWidget {
public:
    QPixmap image;
    std::vector<QPointF> flocons;
    QTimer horloge;

    Banniere() {
        setFixedHeight(250);
        auto* hasard = QRandomGenerator::global();
        for (int i = 0; i < 70; i++)
            flocons.push_back(QPointF(hasard->bounded(1600),
                                      hasard->bounded(250)));
        QObject::connect(&horloge, &QTimer::timeout, this, [this]() {
            for (auto& f : flocons) {
                f.ry() += 1.2;
                if (f.y() > height()) f.ry() = 0;
            }
            update();
        });
        horloge.start(60);
    }

    void paintEvent(QPaintEvent*) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.setRenderHint(QPainter::SmoothPixmapTransform);
        p.fillRect(rect(), QColor("#2a0a10"));
        if (!image.isNull()) {
            // Fond : la couverture en grand, assombrie
            QPixmap fond = image.scaledToWidth(width(),
                Qt::SmoothTransformation);
            p.drawPixmap(0, -(fond.height() - height()) / 3, fond);
            QLinearGradient ombre(0, 0, width(), 0);
            ombre.setColorAt(0.0, QColor(10, 8, 12, 250));
            ombre.setColorAt(0.6, QColor(10, 8, 12, 220));
            ombre.setColorAt(1.0, QColor(40, 5, 12, 150));
            p.fillRect(rect(), ombre);
            // A droite : la couverture nette
            QPixmap net = image.scaledToHeight(height() - 24,
                Qt::SmoothTransformation);
            const int x = width() - net.width() - 40;
            p.drawPixmap(x, 12, net);
            p.setPen(QPen(QColor("#d4af37"), 3));
            p.drawRect(x, 12, net.width(), net.height());
        }
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(255, 255, 255, 170));
        for (const auto& f : flocons)
            p.drawEllipse(f, 2.0, 2.0);
    }
};

// ---------- Le manga choisi est mis en avant ----------
class Vedette : public QStyledItemDelegate {
public:
    QListWidget* liste;
    Vedette(QListWidget* l) : QStyledItemDelegate(l), liste(l) {}

    void paint(QPainter* p, const QStyleOptionViewItem& o,
               const QModelIndex& i) const override {
        const bool choisi = i.row() == liste->currentRow();
        const bool retrait = liste->currentRow() >= 0 && !choisi;
        const QSize taille = choisi ? QSize(116, 172)
                                    : QSize(90, 132);
        const QPixmap image = i.data(Qt::DecorationRole)
            .value<QIcon>().pixmap(taille);
        const QSizeF t = image.deviceIndependentSize();
        const QRect c = o.rect;
        const QRectF cadre(c.center().x() - t.width() / 2,
            c.top() + 4 + (172 - t.height()) / 2,
            t.width(), t.height());

        p->save();
        p->setRenderHint(QPainter::SmoothPixmapTransform);
        p->setOpacity(retrait ? 0.4 : 1.0);
        p->drawPixmap(cadre, image, QRectF(image.rect()));
        if (choisi) {
            p->setPen(QPen(QColor("#ffd76a"), 3));
            p->drawRect(cadre);
        }
        QFont f = o.font;
        f.setPixelSize(choisi ? 13 : 11);
        f.setBold(choisi);
        p->setFont(f);
        p->setPen(QColor(choisi ? "#ffd76a" : "#f2f2f2"));
        const QRect bas(c.left() + 3, c.top() + 180,
                        c.width() - 6, 18);
        p->drawText(bas, Qt::AlignCenter,
            p->fontMetrics().elidedText(
                i.data().toString(), Qt::ElideRight, bas.width()));
        p->restore();
    }
};

// ---------- Logo : le titre avec du style ----------
static QPixmap logoTitre() {
    QPixmap image(420, 80);          // 210 x 40 en net
    image.setDevicePixelRatio(2);
    image.fill(Qt::transparent);
    QPainter p(&image);
    p.setRenderHint(QPainter::Antialiasing);

    // Le titre, en ecriture penchee
    QFont f;
    f.setFamilies({"Segoe Script", "Dancing Script"});
    f.setPixelSize(18);
    f.setBold(true);
    QPainterPath manga, manager;
    manga.addText(12, 28, f, "Manga ");
    const qreal x = 12 + QFontMetricsF(f).horizontalAdvance("Manga ");
    manager.addText(x, 28, f, "Manager");
    p.fillPath(manga, QColor("#ffffff"));
    QLinearGradient or_(0, 8, 0, 34);
    or_.setColorAt(0, QColor("#fff1a8"));
    or_.setColorAt(1, QColor("#e0a82e"));
    p.fillPath(manager, or_);
    return image;
}

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setStyleSheet(style);

    Bibliotheque b;
    b.chargermanga();
    GestionAudio audio;

    QMainWindow fenetre;
    Ui::MainWindow ui;
    ui.setupUi(&fenetre);
    fenetre.setWindowTitle("❄ Manga Manager - Joyeux Noël 🎄");
    ui.racine->setContentsMargins(0, 0, 0, 0);
    ui.vp->setContentsMargins(14, 10, 14, 14);
    ui.vb->setContentsMargins(0, 0, 0, 0);
    ui.logo->setPixmap(logoTitre());
    ui.recherche->setPlaceholderText("Rechercher...");
    ui.recherche->setMaximumWidth(220);

    int choisi = -1;          // ID du manga dans la banniere
    bool scores = true;       // afficher les scores ?
    bool enPause = false;

    // ---------- Contenu de la banniere ----------
    auto* banniere = new Banniere;
    ui.vb->addWidget(banniere);
    auto* colonne = new QVBoxLayout(banniere);
    colonne->setContentsMargins(24, 16, 250, 16);
    auto* titre = new QLabel;
    titre->setStyleSheet("font-size: 22px; font-weight: bold;");
    titre->setWordWrap(true);
    auto* infos = new QLabel;
    infos->setStyleSheet("color: #ffd76a;");
    auto* extrait = new QLabel;
    extrait->setWordWrap(true);
    auto* etat = new QLabel;
    etat->setStyleSheet("color: #9be7a0;");
    colonne->addWidget(titre);
    colonne->addWidget(infos);
    colonne->addWidget(extrait);
    colonne->addStretch();
    colonne->addWidget(etat);

    auto* boutons = new QHBoxLayout;
    auto bouton = [&](const QString& texte, const char* nom) {
        auto* x = new QPushButton(texte);
        x->setObjectName(nom);
        boutons->addWidget(x);
        return x;
    };
    auto* play = bouton("▶ Play", "play");
    auto* resume = bouton("Résumé", "rond");
    auto* persos = bouton("Personnages", "rond");
    auto* pause = bouton("⏸ Pause", "rond");
    auto* stop = bouton("⏹ Stop", "rond");
    auto* volume = new QSlider(Qt::Horizontal);
    volume->setRange(0, 100);
    volume->setValue(int(audio.getVolumeGlobal()));
    volume->setFixedWidth(90);
    boutons->addWidget(new QLabel("🔊"));
    boutons->addWidget(volume);
    boutons->addStretch();
    colonne->addLayout(boutons);

    // ---------- Les musiques du JSON ----------
    std::map<int, std::string> pistes;
    auto lirePistes = [&]() {
        pistes.clear();
        std::ifstream f("mangas.json");
        const auto doc = nlohmann::json::parse(f, nullptr, false);
        if (doc.is_discarded()) return;
        for (const auto& m : doc.at("data")) {
            const auto media = m.value("media",
                nlohmann::json::object());
            const auto a = media.value("audio", nlohmann::json());
            std::string piste;
            if (a.is_object()) piste = a.value("file", "");
            if (a.is_string()) piste = a.get<std::string>();
            pistes[m.value("mal_id", -1)] = piste;
        }
    };
    lirePistes();

    auto chercherManga = [&](int id) -> const Manga* {
        for (const auto& m : b.getListe())
            if (m.getID() == id) return &m;
        return nullptr;
    };

    // Remplit la banniere et, si demande, lance la musique
    auto montrer = [&](int id, bool jouer) {
        const Manga* m = chercherManga(id);
        if (!m) return;
        choisi = id;
        banniere->image = QPixmap(qt(m->getMedia().cover));
        banniere->update();
        titre->setText(qt(m->getTitre()));

        QString ligne = qt(m->getAuteur());
        if (scores)
            ligne = "★ " + QString::number(m->getScore())
                    + "   " + ligne;
        int n = 0;
        for (const auto& g : m->getGenres())
            if (n++ < 3) ligne += "  |  " + qt(g);
        infos->setText(ligne);

        QString debut = qt(m->getSynopsis());
        if (debut.size() > 160) debut = debut.left(160) + "...";
        extrait->setText(debut);

        if (!jouer) return;
        audio.arreter();
        enPause = false;
        pause->setText("⏸ Pause");
        const std::string piste = pistes[id];
        if (!piste.empty() && QFile::exists(qt(piste))) {
            audio.lire(piste);
            etat->setText("♪ Musique en cours");
        } else {
            etat->setText("Pas de musique pour ce manga");
        }
    };

    // ---------- Les rangees qui defilent ----------
    std::map<std::string, QIcon> images;
    auto preparer = [&](QListWidget* r, QPushButton* g,
                        QPushButton* d) {
        r->setViewMode(QListView::IconMode);
        r->setFlow(QListView::LeftToRight);
        r->setWrapping(false);
        r->setMovement(QListView::Static);
        r->setWordWrap(true);
        r->setIconSize(QSize(110, 160));
        r->setGridSize(QSize(128, 205));
        r->setFixedHeight(212);
        r->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        r->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        r->setHorizontalScrollMode(QListView::ScrollPerPixel);
        r->setItemDelegate(new Vedette(r));

        // Met ce manga en avant, au milieu, avec sa musique
        auto choisir = [&, r](int rang) {
            if (rang < 0 || rang >= r->count()) return;
            ui.rangee1->setCurrentRow(-1);
            ui.rangee2->setCurrentRow(-1);
            r->setCurrentRow(rang);
            auto* barre = r->horizontalScrollBar();
            const QRect c = r->visualItemRect(r->item(rang));
            auto* a = new QPropertyAnimation(barre, "value", r);
            a->setDuration(300);
            a->setEndValue(barre->value() + c.center().x()
                           - r->viewport()->width() / 2);
            a->start(QAbstractAnimation::DeleteWhenStopped);
            montrer(r->item(rang)->data(Qt::UserRole).toInt(),
                    true);
        };
        g->setStyleSheet("font-size: 34px;");
        d->setStyleSheet("font-size: 34px;");
        QObject::connect(g, &QPushButton::clicked, [r, choisir]() {
            choisir(std::max(r->currentRow() - 1, 0));
        });
        QObject::connect(d, &QPushButton::clicked, [r, choisir]() {
            choisir(r->currentRow() + 1);
        });
        QObject::connect(r, &QListWidget::itemClicked,
            [r, choisir](QListWidgetItem* item) {
                choisir(r->row(item));
            });
    };
    preparer(ui.rangee1, ui.gauche1, ui.droite1);
    preparer(ui.rangee2, ui.gauche2, ui.droite2);

    auto remplir = [&](QListWidget* r,
                       const std::vector<Manga>& mangas) {
        r->clear();
        for (const auto& m : mangas) {
            const std::string c = m.getMedia().cover;
            if (!images.count(c)) images[c] = QIcon(qt(c));
            auto* item = new QListWidgetItem(images[c],
                                             qt(m.getTitre()));
            item->setData(Qt::UserRole, m.getID());
            item->setToolTip(qt(m.getTitre()));
            r->addItem(item);
        }
    };

    // ---------- Tous, Top 5, Trier, Filtrer, Recherche ----------
    auto afficher = [&](const QString& nom,
                        const std::vector<Manga>& liste) {
        ui.titreResultats->setText(nom);
        remplir(ui.rangee1, liste);
        if (liste.empty()) return;
        ui.rangee2->setCurrentRow(-1);
        ui.rangee1->setCurrentRow(0);
        montrer(liste[0].getID(), false);
    };

    // Le bouton touche devient bleu
    auto bleu = [&](QPushButton* actif) {
        for (auto* x : {ui.boutonTous, ui.boutonTop5,
                        ui.boutonTrier, ui.boutonScore})
            x->setStyleSheet(x == actif
                ? "background: #1e6eff; color: white;"
                  "border-radius: 10px;"
                : "");
    };
    for (auto* x : {ui.boutonTous, ui.boutonTop5,
                    ui.boutonTrier, ui.boutonScore})
        QObject::connect(x, &QPushButton::clicked,
                         [bleu, x]() { bleu(x); });

    auto parScore = [](const Manga& x, const Manga& y) {
        return x.getScore() > y.getScore();
    };

    QObject::connect(ui.boutonTous, &QPushButton::clicked, [&]() {
        ui.recherche->clear();
        afficher("Tous les mangas", b.getListe());
    });
    QObject::connect(ui.boutonTop5, &QPushButton::clicked, [&]() {
        std::vector<Manga> liste = b.getListe();
        std::sort(liste.begin(), liste.end(), parScore);
        if (liste.size() > 5)
            liste.erase(liste.begin() + 5, liste.end());
        afficher("Top 5", liste);
    });

    // Un bouton qui ouvre une liste sous lui
    auto brancher = [](QPushButton* x, QMenu* menu) {
        QObject::connect(x, &QPushButton::clicked, [x, menu]() {
            menu->popup(x->mapToGlobal(QPoint(0, x->height())));
        });
    };
    auto choix = [](QMenu& menu, const QString& nom,
                    std::function<void()> action) {
        QObject::connect(menu.addAction(nom),
            &QAction::triggered, action);
    };

    QMenu trier, filtrer, gerer;
    brancher(ui.boutonTrier, &trier);
    brancher(ui.boutonScore, &filtrer);
    brancher(ui.boutonGerer, &gerer);

    auto trierPar = [&](const QString& nom,
        std::function<bool(const Manga&, const Manga&)> avant) {
        choix(trier, nom, [&, nom, avant]() {
            std::vector<Manga> liste = b.getListe();
            std::sort(liste.begin(), liste.end(), avant);
            afficher("Trié " + nom.toLower(), liste);
        });
    };
    trierPar("Par ID", [](const Manga& x, const Manga& y) {
        return x.getID() < y.getID();
    });
    trierPar("Par score", parScore);
    trierPar("Par chapitres", [](const Manga& x, const Manga& y) {
        return x.getChapitres() > y.getChapitres();
    });
    trierPar("Par titre", [](const Manga& x, const Manga& y) {
        return x.getTitre() < y.getTitre();
    });

    for (double mini : {9.0, 8.5, 8.0}) {
        const QString nom = "Score " + QString::number(mini)
                            + " et plus";
        choix(filtrer, nom, [&, mini, nom]() {
            std::vector<Manga> liste;
            for (const auto& m : b.getListe())
                if (m.getScore() >= mini) liste.push_back(m);
            afficher(nom, liste);
        });
    }

    QObject::connect(ui.recherche, &QLineEdit::textChanged,
        [&](const QString& mot) {
            std::vector<Manga> liste;
            for (const auto& m : b.getListe())
                if (qt(m.getTitre())
                        .contains(mot, Qt::CaseInsensitive))
                    liste.push_back(m);
            afficher(mot.isEmpty() ? "Tous les mangas"
                                   : "Recherche", liste);
        });

    // ---------- Les genres ----------
    auto montrerGenre = [&](const std::string& genre) {
        std::vector<Manga> liste;
        for (const auto& m : b.getListe())
            for (const auto& g : m.getGenres())
                if (g == genre) { liste.push_back(m); break; }
        remplir(ui.rangee2, liste);
    };
    std::vector<QPushButton*> genres;
    for (const std::string g : {"Action", "Adventure", "Comedy",
             "Drama", "Fantasy", "Romance", "Sports"}) {
        auto* x = new QPushButton(qt(g));
        x->setObjectName("genre");
        x->setCheckable(true);
        x->setAutoExclusive(true);
        ui.hg->addWidget(x);
        genres.push_back(x);
        QObject::connect(x, &QPushButton::clicked,
            [&, g]() { montrerGenre(g); });
    }
    ui.hg->addStretch();

    // ---------- Play, Resume, Personnages, Son ----------
    QObject::connect(play, &QPushButton::clicked, [&]() {
        const Manga* m = chercherManga(choisi);
        if (!m) return;
        audio.mettreEnPause();
        enPause = true;
        pause->setText("▶ Reprise");
        const std::string video = m->getMedia().trailer;
        QUrl url(qt(video));
        if (QFile::exists(qt(video)))
            url = QUrl::fromLocalFile(
                QDir::current().absoluteFilePath(qt(video)));
        else if (video.empty())
            url = QUrl(qt(lienRecherche(m->getTitre())));
        QDesktopServices::openUrl(url);
    });

    // Une fenetre avec du texte qu'on peut faire defiler
    auto lire = [&](const QString& nom, const QString& texte) {
        QDialog d(&fenetre);
        d.setWindowTitle(nom);
        d.resize(620, 430);
        QVBoxLayout v(&d);
        QTextBrowser zone;
        zone.setPlainText(texte);
        QPushButton fermer("Fermer");
        v.addWidget(&zone);
        v.addWidget(&fermer);
        QObject::connect(&fermer, &QPushButton::clicked,
                         &d, &QDialog::accept);
        d.exec();
    };
    QObject::connect(resume, &QPushButton::clicked, [&]() {
        const Manga* m = chercherManga(choisi);
        if (m) lire(qt(m->getTitre()), qt(m->getSynopsis()));
    });
    QObject::connect(persos, &QPushButton::clicked, [&]() {
        const Manga* m = chercherManga(choisi);
        if (!m) return;
        QString t;
        for (const auto& p : m->getPersonnages())
            t += "• " + qt(p.nom) + "  (" + qt(p.role) + ")\n\n";
        if (t.isEmpty()) t = "Aucun personnage disponible.";
        lire("Personnages - " + qt(m->getTitre()), t);
    });
    QObject::connect(pause, &QPushButton::clicked, [&]() {
        if (enPause) audio.reprendre();
        else audio.mettreEnPause();
        enPause = !enPause;
        pause->setText(enPause ? "▶ Reprise" : "⏸ Pause");
    });
    QObject::connect(stop, &QPushButton::clicked, [&]() {
        audio.arreter();
        etat->setText("Musique arrêtée");
    });
    QObject::connect(volume, &QSlider::valueChanged, [&](int v) {
        audio.reglerVolumeGlobal(float(v));
    });

    // ---------- Gerer : ajouter, modifier, supprimer ----------
    auto actualiser = [&](int id) {
        b = Bibliotheque();
        b.chargermanga();
        lirePistes();
        ui.recherche->clear();
        afficher("Tous les mangas", b.getListe());
        montrerGenre("Action");
        if (!chercherManga(id) && !b.getListe().empty())
            id = b.getListe()[0].getID();
        montrer(id, false);
    };

    // operation : 1 = ajouter, 2 = modifier, 3 = supprimer
    auto modifier = [&](int operation) {
        try {
            std::ifstream entree("mangas.json");
            Json doc = Json::parse(entree);
            entree.close();
            Json& mangas = doc.at("data");
            bool ok = true;
            int id = choisi;

            if (operation == 1) {
                id = QInputDialog::getInt(&fenetre, "Ajouter",
                    "ID :", 1, 1, 9999999, 1, &ok);
                if (!ok) return;
                if (chercher(mangas, "mal_id", id) != -1) {
                    QMessageBox::warning(&fenetre, "Erreur",
                        "Cet ID existe déjà.");
                    return;
                }
            }
            const int pos = chercher(mangas, "mal_id", id);

            if (operation == 3) {
                const auto r = QMessageBox::question(&fenetre,
                    "Supprimer", "Supprimer " + titre->text()
                    + " ?");
                if (r != QMessageBox::Yes) return;
                mangas.erase(static_cast<std::size_t>(pos));
            } else {
                const QString ancien =
                    operation == 2 ? titre->text() : QString();
                const QString nom = QInputDialog::getText(&fenetre,
                    "Titre", "Titre :", QLineEdit::Normal,
                    ancien, &ok);
                if (!ok || nom.trimmed().isEmpty()) return;
                const int chapitres = QInputDialog::getInt(&fenetre,
                    "Chapitres", "Chapitres :", 1, 0, 100000,
                    1, &ok);
                if (!ok) return;
                const double note = QInputDialog::getDouble(&fenetre,
                    "Score", "Score (0 à 10) :", 8, 0, 10, 2, &ok);
                if (!ok) return;
                if (operation == 1) {
                    Json neuf;
                    neuf["mal_id"] = id;
                    neuf["characters"] = Json::array();
                    mangas.push_back(neuf);
                }
                Json& m = operation == 1 ? mangas.back()
                                         : mangas[pos];
                m["title"] = nom.toStdString();
                m["chapters"] = chapitres;
                m["score"] = note;
            }

            if (!sauvegarder(doc, "mangas.json")) {
                QMessageBox::warning(&fenetre, "Erreur",
                    "Échec de la sauvegarde.");
                return;
            }
            actualiser(id);
        } catch (const std::exception& e) {
            QMessageBox::warning(&fenetre, "Erreur", e.what());
        }
    };
    choix(gerer, "Ajouter un manga", [&]() { modifier(1); });
    choix(gerer, "Modifier ce manga", [&]() { modifier(2); });
    choix(gerer, "Supprimer ce manga", [&]() { modifier(3); });
    choix(gerer, "Afficher / cacher les scores", [&]() {
        scores = !scores;
        montrer(choisi, false);
    });

    // ---------- Depart ----------
    afficher("Tous les mangas", b.getListe());
    genres[0]->setChecked(true);
    montrerGenre("Action");
    bleu(ui.boutonTous);

    fenetre.showMaximized();
    return app.exec();
}
