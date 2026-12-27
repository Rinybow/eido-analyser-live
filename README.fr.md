# Eido Analyser

**Suis tes temps de chasse aux Eidolons en direct sur Warframe, en solo ou en escouade.** L’overlay transparent affiche Water, les temps entre chaque membre, Last Limb, Shrine et Capshot. Tu peux suivre un seul Teralyst ou enchaîner les tricaps toute la nuit.

**[Télécharger la v0.14.0 (test) pour Windows x64](downloads/Eido-Analyser-0.14-Windows-x64.zip?raw=1)** · [Nouveautés en anglais](CHANGELOG.md) · [English](README.md) / [Français](README.fr.md) · [Confidentialité et sécurité](#confidentialité-et-sécurité)

![Illustration de l’accueil en solo et de l’overlay du Gantulyst avec des temps d’exemple](docs/preview.svg)

*Illustration avec des temps d’exemple.* **Pour tester sans lancer Warframe**, ouvre **Réglages → Placer sur l’écran**.

## Démarrer une chasse

Décompresse le ZIP et lance `Eido Analyser.exe`. Aucun compte, aucune installation, aucun droit administrateur requis.

| Mode | Comment démarrer |
| --- | --- |
| **Solo** | Lance ta chasse. Tes runs restent sur ton PC. |
| **Hôte** | Clique sur **Créer une session** puis **Copier le code**. Partage ce code avec trois coéquipiers maximum. |
| **Client** | Clique sur **Rejoindre → Coller le code → Confirmer**. L’application arrête de lire ton journal et affiche les temps de l’hôte. |

**Après la chasse**, ouvre **Statistiques → Bilan de nuit** pour comparer tes meilleurs temps et tes moyennes. Les Teralysts seuls et les tricaps sont comptés séparément. Si tu as activé les sauvegardes CSV, retrouve tes runs dans **Réglages → Historique**.

**Nouveau code** remplace l’invitation en gardant la chasse. **Révoquer le code** arrête le partage et repasse en solo. Les anciens clients gardent les temps déjà reçus. En cas de coupure, le relais cesse de servir l’ancien code 12,5 s après le dernier envoi.

**Aller-retour** mesure le trajet client → relais → hôte → relais → client environ toutes les 15 s. Le temps inclut les attentes réseau. Les deux joueurs doivent utiliser la v0.14 ou plus récente. Le délai du relais seul reste indiqué séparément.

<details>
<summary>Overlay, historique et mises à jour</summary>

### Affichage

- L’overlay automatique est activé par défaut. **Avant la chasse** affiche l’état de la connexion et le compte à rebours de Cetus, même sur le bureau. Vert indique que le journal ou la connexion est disponible. Orange indique une attente. Le symbole ~ signale une estimation, ajustée dès qu’un repère horaire des Plaines est disponible.
- Dans **Réglages**, choisis la taille (80, 100, 120 ou 140 %). Déverrouille l’overlay pour le déplacer ou réinitialiser sa position. Clique sur **Placer sur l’écran**, déplace l’aperçu puis valide la position.
- Chaque Eidolon remplace le précédent. Water, les temps des membres, Capshot et le numéro du run restent visibles. Le compte à rebours avant le jour est facultatif.
- **Last Limb** mesure le temps depuis le début du run jusqu’au dernier membre. **Autel** (Shrine) apparaît au lancement du Gantulyst et de l’Hydrolyst. Tu peux masquer chaque valeur séparément.

### Sessions et sauvegardes

- **2/4** signifie un hôte et un spectateur actif. Le compteur inclut les clients et les onglets web connectés, indépendamment de l’escouade en jeu. Les anciens clients sans identifiant temporaire restent invisibles. Les identifiants expirent après 10 secondes sans requête, plus le délai de rafraîchissement du relais.
- Les pseudos restent sur ton PC. Un point d’interrogation indique une Warframe déduite des événements. L’historique en direct disparaît à l’arrêt de la session, au renouvellement du journal ou à la fermeture du logiciel.
- Un seul tricap suffit pour consulter le bilan, même si tu démarres en milieu de nuit. Les runs Teralyst sont comptés à la sortie des Plaines, du début du run à la capture. L’application garde 48 tentatives en mémoire et partage les 16 dernières en session. Les runs sont regroupés sur une période de 50 minutes avant la dernière rencontre.
- **Réglages → Choisir le dossier** active les sauvegardes CSV en solo et en tant qu’hôte. Chaque extraction détectée enregistre les temps en millisecondes, sans pseudos ni lignes du journal. **Ouvrir le dossier** affiche les fichiers. Désactiver les sauvegardes conserve les fichiers existants.
- **Historique** lit les 200 dernières sauvegardes compatibles du dossier choisi. Les dates de modification sont en UTC. Les moyennes et records utilisent les temps positifs enregistrés. Un tiret indique une valeur absente, notamment dans les anciens fichiers.

### Mises à jour

- **Réglages** permet de gérer le bilan de fin de nuit, la réduction dans la zone de notification, les diagnostics et les mises à jour. La vérification au démarrage est désactivée par défaut.
- **Vérifier les mises à jour** compare la version installée à celle de GitHub, versions bêta comprises. L’application consulte `downloads/version.json` via l’API GitHub avec l’identifiant du dépôt (1504973666), puis la dernière release si nécessaire. Elle ne transmet ni journal ni code de session.
- **Mettre à jour** récupère l’exécutable depuis la branche ou le tag correspondant et vérifie son SHA-256 avec la valeur du même dépôt.
- Quitte la session et attends la fin de la chasse pour installer la mise à jour. Utilise un dossier local accessible en écriture. Clique sur **Relancer** après vérification. Si le remplacement est interrompu, redonne au fichier de sauvegarde `.bak` le nom de l’exécutable d’origine.
- Les diagnostics conservent uniquement les huit derniers événements de connexion en mémoire. Le lecteur exige un disque local fixe et refuse les points de réanalyse sur le dossier Warframe et le fichier EE.log.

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

**Sur ton PC**, l’application conserve les réglages dans le registre Windows et les [sauvegardes CSV facultatives](windows/archive.h) dans le dossier choisi. Une mise à jour conserve une copie de l’ancien exécutable.

**L’exécutable n’est pas signé.** Le SHA-256 permet de détecter un téléchargement corrompu. Il ne garantit pas l’identité de l’éditeur.

---

*Eido Analyser est un projet communautaire indépendant, sans affiliation à Digital Extremes (DE), le studio qui développe Warframe. DE ne cautionne pas officiellement cet outil. Aucun outil tiers ne peut garantir l’absence de sanctions.*
