# Eido Analyser

![Windows x64](https://img.shields.io/badge/Windows-x64-163343?style=flat-square) [![Latest release](https://img.shields.io/github/v/release/Rinybow/eido-analyser-live?label=Stable&color=18766e&style=flat-square)](https://github.com/Rinybow/eido-analyser-live/releases/latest) [![Windows build](https://github.com/Rinybow/eido-analyser-live/actions/workflows/windows.yml/badge.svg?branch=main)](https://github.com/Rinybow/eido-analyser-live/actions/workflows/windows.yml)　 [English](README.md) · [Français](README.fr.md)

Suis tes **temps de chasse aux Eidolons** en direct dans Warframe. Un Teralyst, un seul trio ou une nuit entière, en solo ou avec trois coéquipiers maximum.

> **Eido Analyser lit le fichier `EE.log` de Warframe en lecture seule pour calculer et afficher tes temps.** Il n’écrit jamais dans ce journal, ne modifie aucun fichier du jeu, n’accède pas à sa mémoire et n’effectue aucune action à ta place.

**[Télécharger la v0.17.1 pour Windows x64](downloads/Eido-Analyser-0.17.1-Windows-x64.zip?raw=1)** · [Nouveautés](CHANGELOG.md) · [Confidentialité et sécurité](#confidentialité-et-sécurité)

![Accueil en solo avec progression de la nuit à Cetus et overlay du Gantulyst montrant Water, les membres, Capshot, Last Limb et Shrine](docs/preview.svg)

*Illustration avec des temps d’exemple.* Pour tester l’overlay avant de lancer Warframe, ouvre **Réglages → Placer sur l’écran**.

## Démarrer une chasse

Décompresse le ZIP et lance `Eido Analyser.exe`. Aucun compte, aucune installation, aucun droit administrateur requis.

| Mode | Comment démarrer |
| --- | --- |
| **Solo** | Lance ta chasse. Le mode solo démarre automatiquement et tes runs restent sur ton PC. |
| **Hôte** | Clique sur **Créer une session → Copier le code**. Dès que **Copié !** apparaît, partage le même code avec ton escouade. |
| **Client** | Clique sur **Rejoindre → Coller le code → Confirmer**. L’application cesse de lire ton journal et affiche les temps de l’hôte. |

**Connexion perdue ?** Le client se reconnecte automatiquement et récupère les temps récents encore disponibles chez l’hôte.

## Guide rapide

<details>
<summary><strong>Placer l’overlay et lire le cycle de Cetus</strong></summary>

**Réglages → Thème** · 11 palettes enregistrées localement. Le bilan PNG reprend le thème choisi. Les couleurs de l’overlay restent indépendantes.

![Illustration des réglages réunis sur une page, avec aperçu de l’overlay, interrupteurs, sauvegardes et mises à jour](docs/settings.svg)

1. Ouvre **Réglages**, désactive **Verrouiller**, puis clique sur **Placer sur l’écran**.
2. Déplace l’aperçu, valide la position et réactive le verrouillage.
3. Choisis la taille (80, 100, 120 ou 140 %) et l’opacité. Tu peux masquer séparément **Last Limb**, le temps d’autel et le compte à rebours avant le jour.

La barre indique la part du jour ou de la nuit déjà écoulée. Le compteur affiche le temps restant. Le symbole ~ signale une estimation en attendant un repère horaire des Plaines. **Avant la chasse** affiche le compteur et l’état de la connexion entre deux runs. Vert signifie prêt, orange indique une attente.

</details>

<details>
<summary><strong>Changer de code ou arrêter le partage</strong></summary>

- **Nouveau code** remplace l’invitation en conservant la chasse en cours. Envoie le nouveau code aux joueurs qui doivent se reconnecter.
- **Révoquer le code** coupe le partage et te remet en solo. Les joueurs gardent les temps déjà reçus.
- Si le relais est inaccessible, l’ancien code cesse de donner accès aux données 12,5 secondes après le dernier envoi.

**2/4** correspond à un hôte et un spectateur actif. Le compteur inclut les applications et les onglets connectés. Les anciens clients sans identifiant temporaire peuvent manquer au décompte.

</details>

<details>
<summary><strong>Comprendre la latence et la reconnexion</strong></summary>

**Relais** indique la durée d’une requête au serveur, après déduction de l’attente signalée. **Aller-retour vers l’hôte** mesure le trajet client → relais → hôte → relais → client, attente comprise. Il faut la v0.14 ou plus récente sur les deux PC. La mesure se renouvelle environ toutes les 15 secondes. Elle est distincte du ping de Warframe.

Les tentatives de reconnexion sont espacées de 0,5 à 8 secondes. L’hôte peut partager jusqu’à 16 runs récents sur 50 minutes. Le relais ne peut pas récupérer les runs plus anciens.

</details>

<details>
<summary><strong>Consulter un seul trio ou sauvegarder une nuit</strong></summary>

**Statistiques → Bilan de nuit** affiche les captures, records et moyennes dès le premier trio, même si tu commences en milieu de nuit. Les Teralysts seuls sont comptés séparément à la sortie des Plaines. L’application garde jusqu’à 48 tentatives en mémoire.

Dans **Réglages → Choisir le dossier**, active les sauvegardes CSV facultatives en solo ou en tant qu’hôte. Chaque extraction enregistre les temps en millisecondes. **Historique** lit jusqu’à 200 sauvegardes récentes. Les dates sont en UTC. Un tiret indique une valeur absente. **Ouvrir le dossier** affiche les fichiers. Désactiver la sauvegarde conserve les fichiers existants.

</details>

<details>
<summary><strong>Mettre Eido Analyser à jour</strong></summary>

Après la chasse, quitte la session. Clique sur la notification orange puis sur **Mettre à jour**. Dès la v0.15.2, redémarrage automatique après vérification. Les versions précédentes demandent encore un clic sur **Relancer**.

La vérification au démarrage est activée sur les nouvelles installations. Les préférences existantes sont conservées. Active **Réglages → Au démarrage** pour voir une petite flèche si une mise à jour est disponible. Le téléchargement nécessite confirmation. L’application interroge le dépôt GitHub `1504973666` sans transmettre ton journal ni ton code. Si le remplacement est interrompu, redonne au fichier de sauvegarde `.bak` le nom de l’exécutable d’origine.

</details>

<details>
<summary>Compilation, calcul des temps et réseau</summary>

### Compilation

Linux x86-64, GCC, GNU ld avec i386pep, Python 3 et Node 24 pour les tests du relais uniquement.

```sh
make test build
python3 windows/package.py
```

Pour reproduire le binaire à l’identique, utilise Debian x86-64, GCC 14.2.0-19, GNU ld 2.44 et Python 3.12.16. La CI compare deux compilations sur la même machine.

Lance `node site/server.mjs` pour ouvrir la visionneuse sur http://127.0.0.1:3097/live. Le partage nécessite un relais compatible à l’adresse HTTPS de `windows/net.h`.

### Calcul des temps

Les calculs utilisent des millisecondes entières. Ces valeurs reprennent celles de la v0.12. Vérifie-les sur de nouveaux journaux si les animations changent.

| Mesure | Calcul |
| --- | --- |
| Water | Premier membre détruit − apparition |
| Limb | Intervalle entre deux membres détruits − 17 186 ms |
| Capshot | Capture ou élimination − dernier membre détruit − 48 099 ms |
| Last Limb | Dernier membre détruit − début du run |
| Shrine | Activation de l’autel − capture précédente − 15 000 ms |
| Real time | Fin de l’Hydrolyst − début de la rencontre + 15 000 ms |

Les temps négatifs sont conservés. L’ancienne référence de 48 109 ms sert uniquement aux tests de relecture.

### Réseau

Les notifications Windows déclenchent la lecture du journal sans analyser les autres fichiers. Une lecture périodique couvre les notifications tardives. Le relais peut attendre jusqu’à 1,8 seconde et répond dès que l’hôte publie un changement. Avec un ancien relais, le client attend 150 ms en chasse et 450 ms hors chasse entre les requêtes.

En cas de coupure, le délai entre les tentatives augmente de 0,5 à 8 secondes. À la reconnexion, le client redemande les données encore disponibles chez l’hôte. Aucun port supplémentaire à ouvrir.

</details>

## Confidentialité et sécurité

**Le seul fichier de Warframe lu par Eido Analyser est `%LOCALAPPDATA%\Warframe\EE.log`.** Vérifie son chemin et la connexion dans **Réglages → Confidentialité et sécurité**.

| Protection | Fonctionnement |
| --- | --- |
| ✅ **Lecture seule** | L’application ouvre [`EE.log`](windows/tail.h) en lecture seule et n’y écrit rien. |
| ✅ **Fichiers du jeu** | Aucune modification de Warframe, injection de code ou automatisation des commandes. |
| ✅ **Mémoire du jeu** | L’application calcule les temps à partir du journal, sans lire ni modifier la mémoire du jeu. |
| ✅ **Code de session** | Le code donne accès aux résultats partagés. Il ne permet aucun contrôle à distance du PC. |
| ✅ **Accès de l’hôte** | La [clé privée de publication](windows/session.h) reste distincte du code partagé. |
| ✅ **Vie privée** | Aucun envoi du journal, de ses lignes ou des pseudos. |
| ✅ **HTTPS** | Les [sessions en direct](windows/net.h) et les [mises à jour GitHub](windows/desktop.h) utilisent des connexions chiffrées. |
| ✅ **Intégrité des mises à jour** | L’application compare le SHA-256 du fichier téléchargé à la valeur publiée avant installation. |

**Quand tu héberges une session**, le relais reçoit les métadonnées de connexion, les temps et les résultats des 16 derniers runs au maximum. Toute personne disposant du code peut consulter ces résultats. Partage-le uniquement avec ton escouade.

**Sur ton PC**, l’application conserve les réglages dans le registre Windows et les [sauvegardes CSV facultatives](windows/archive.h) dans le dossier choisi. Après redémarrage, la sauvegarde temporaire est supprimée si Windows le permet.

**L’exécutable n’est pas signé.** Le SHA-256 permet de détecter un téléchargement corrompu. Il ne garantit pas l’identité de l’éditeur.

---

**Créé par Rainbow** · Merci à Ban pour les tests bêta · [GitHub](https://github.com/Rinybow/eido-analyser-live)

*Eido Analyser est un projet communautaire indépendant, sans affiliation à Digital Extremes (DE), le studio qui développe Warframe. DE ne cautionne pas officiellement cet outil. Aucun outil tiers ne peut garantir l’absence de sanctions.*
