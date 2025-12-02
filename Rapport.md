1. Introduction

    Ce projet a pour objectif de concevoir et développer un système d’information médical centralisé permettant la gestion des patients, des professionnels de santé, des consultations et des dossiers médicaux. Le système doit répondre aux besoins d’un établissement de santé en matière de traçabilité, sécurité et accessibilité des données médicales.


2. Problématique

     Les établissements de santé font face à des défis majeurs :

      -Dispersion des informations patient entre différents services.

      -Manque de centralisation des antécédents médicaux.

      -Difficulté de gestion des accès pour les professionnels de santé.

      -Absence d’outils de suivi statistique pour la direction.


3. Exposition de la solution

     Pour résoudre efficacement ce problème, nous nous sommes réunis en groupe; afin de mettre en place une application console en C++ permettant :

      -La gestion complète des dossiers patients.

      -L’administration des comptes utilisateurs avec gestion des rôles.

      -La planification des consultations.

      -La gestion des examens, prescriptions et antécédents.

      -La génération de statistiques.


4. Modélisation

     La modélisation du système repose sur une approche orientée objet et inclut :

      -L’identification des acteurs (Patient, Médecin, Infirmier, Admin) et leurs rôles dans le système

     -La définition des cas d’utilisation.

     -L'identification des objets du système et leurs caractéristiques.

     -L'identification des classes, leurs attributs et méthodes.

     -La conception des diagrammes UML : use case, séquence, classe.

5. Diagrammes de cas d'utilisation + brève description


6. Description textuellees des cas d'utilisations

     ## 1
     - Nom du use case:  Créer dossier patient
     - Acteurs :  Infirmier
     - Données en entrées: Les infos usuelles du patient (nom, prénom, âge, taille)
     - Pré-conditions : 
     - le compte de l'infirmier existe
     - l'infirmier s'est préalablement authentifié
     - Scénarios principales :
     -  ``1`` l'infirmier choisis dans son menu l'option créer un nouveau dossier
     - ``2`` il entre les infos du patient dans l'ordre suivant (nom, prénoms, âge, taille)
     - ``3`` il confirme la création du dossier (en répondant oui)
     - ``4`` il est retourné dans son menu
     - Scénarios alternatifs :
     -  ``1``  
        - ``1``   l'infirmier choisis dans son menu une option autre que créer un nouveau dossier
        - ``2``  il ne sera donc pas rediriger vers les données à remplir pour la création du doosier
        - ``3`` il est redirigé vers la sortie de l'option qu'il aurait choisis
     - ``3``
         -  ``1`` il ne confirme pas la création du dossier (en répondant non)
         - ``2`` le dossier n'est pas crée 
         - ``3`` il est retourné vers son menu
     - Scénarios d'erreurs :
     - ``2`` 
        - ``1`` Il y a des erreurs comme (n'envoyer aucune réponse pour les champs à remplir, l'envoie de lettre à la place de nombres pour les champs comme âge et taille, ...)
        - ``2`` Il est informé de son erreur
        - ``3`` il a 3 tentatives pour la corriger (pour chacune des tentatuves si l'erreur se répète, on l'en informe encore)
        - ``4`` après épuisement des 3 tentatives la création du dossier est annulé 
        - ``5`` il est redirigé vers son menu
     - Post-conditions :
     - ``1`` Un dossier d'un patient est crée 
     - ``2`` aucun dossier n'est crée, cela dans les cas ``2`` ``1``, ``1`` ``1`` et ``3`` ``1`` 


     ## 2
     - Nom du use case:  S'authentifier
     - Acteurs :  Infirmier / médecin / admin
     - Données en entrées: Les infos usuelles du user (username, password)
     - Pré-conditions : 
     - the user account already exist
     - il connait ses identifiants
     - Scénarios principales :
     -  ``1`` l'user choisis dans son menu l'option se connecter
     - ``2`` il entre les infos de connexion notamment username et password
     - ``3`` il est accède à son menu
     - Scénarios alternatifs :
     -  ``1``  
        - ``1``   l'infirmier choisis dans son menu une option autre que se connecter
        - ``2``  il ne sera donc pas rediriger vers les données à remplir pour la connexion
        - ``3`` il est redirigé vers la sortie de l'option qu'il aurait choisis
     - Scénarios d'erreurs :
     - ``2`` 
        - ``1`` Il y a des erreurs comme (n'envoyer aucune réponse pour les champs à remplir, l'envoie de lettre à la place de nombres pour les champs comme âge et taille, ...)
        - ``2`` Il est informé de son erreur
        - ``3`` il a 3 tentatives pour la corriger (pour chacune des tentatuves si l'erreur se répète, on l'en informe encore)
        - ``4`` après épuisement des 3 tentatives la création du dossier est annulé 
        - ``5`` il est redirigé vers son menu
     - Post-conditions :
     - ``1`` Un dossier d'un patient est crée 
     - ``2`` aucun dossier n'est crée, cela dans les cas ``2`` ``1``, ``1`` ``1`` et ``3`` ``1`` 


     ## 3
     - Nom du use case:  Modifier dossier patient
     - Acteurs :  Médecin 
     - Données en entrées: dossier patient choisi par le médecin, le cas d'utilisation commence lorsque le médecin clique sur le bouton "modifier dossier patient"
     - Pré-conditions : 
     - 
     - 
     - Scénarios principales :
     - ``1`` Le système demande au  médecin de saisir son password pour confirmation de son identité
     - ``2`` le médecin saisit son mot de passe et valide 
     - ``3``  Le systéme lui présente le dossier à modifier
     - ``4`` Le médecin compète ou modifie le dossier et valide       
     - ``5`` Le système informe que le dossier est mis à jour 
     - Scénarios alternatifs :
     - Scénarios d'erreurs :
     - ``2`` 
        - ``1`` Le médecin n'entre pas son bon password
        - ``2`` Retour à l'étape  2
     - Post-conditions :
     - ``1`` Un dossier du patient est modifié


     ## 4
     - Nom du use case:  Création des comptes utilisateurs
     - Acteurs :  Administrateur du système
     - Données en entrées: 
     - Nom et prénom 
     - Rôle (Médecin, Infirmier)
     - Pré-conditions : 
     - L'administrateur est authentifié et connecté
     - Le système est opérationnel et accessible
     - Les rôles et permissions sont pré-définis dans le système
     - Scénarios principales :
     - ``1`` L'administrateur sélectionne "Créer un nouvel utilisateur"
     - ``2`` L'administrateur remplit le formulaire de création :  Nom, prénom, email, sélection du rôle, informations spécifiques selon le rôle
     - ``3``  Le système attribue automatiquement les droits de base selon le rôle
     - ``4`` Affichage des droits attribués pour validation
     - ``5`` Le système génère un identifiant unique et mot de passe pour l'utilisateur crée
     -  ``6`` Envoie automatique dans la console
     -  ``7`` Le système enregistre le compte avec statut "Actif"
     - Scénarios alternatifs :
     - Scénarios d'erreurs :
     - Post-conditions :
     - ``1`` Un compte utilisateur est créé selon le rôle

     ## 5
     - Nom du use case:  Consulter dossier patient
     - Acteurs :  Médecin 
     - Données en entrées:  Numéro matricule du patient précédemment reçu lors de l'annonce de la consultation
     - Pré-conditions : 
     - Authentification du médecin
     - 
     - Scénarios principales :
     - ``1`` Le médecin sélectionne "Consulter dossier patient"
     - ``2`` Le système lui demande d'entrer le matricule du patient
     - ``2`` le médecin saisit le numéro matricul du patient
     - ``3``  Le systéme lui présente le dossier à consulter
     - ``4`` Le système le retourne à son menu
     - Scénarios alternatifs :
     - Scénarios d'erreurs :
     - ``2`` 
        - ``1`` Le médecin n'entre pas un matricul valide
        - ``2`` On le lui notifie que le dossier n'existe pas 
        - ``3`` il est retourné à son menu
     - Post-conditions :
     - ``1`` le dossier du patient est consulté

7. Quelques diagrammes de séquences


8. Diagramme de classe + description


9. Description de l'implémentation

      Architecture technique :

     Langage : C++

     Raison : Performance native, contrôle bas niveau pour la gestion mémoire, large écosystème de bibliothèques, compatibilité multiplateforme

     Justification : Un système médical doit être rapide et fiable, surtout avec de grands volumes de données patients

     Structure : Architecture modulaire avec séparation .h/.cpp

     Raison : Compilation séparée réduit les temps de build, meilleure organisation du code, réutilisation facilitée

     Justification : Dans un projet d'équipe, cette séparation permet un développement parallèle efficace

     Standard Template Library (STL)

     Conteneurs : vector, map, list

     Raison : Évite de réinventer la roue, structures optimisées et testées, gestion automatique de la mémoire

     Justification : vector pour les listes de prescriptions, map pour les modifications de consultations (clé-valeur)

     Smart Pointers (unique_ptr, shared_ptr)

     Raison : Prévention des fuites mémoire, sécurité RAII (Resource Acquisition Is Initialization), propriété claire des ressources

     Justification : Essentiel dans un système qui doit tourner 24/7 sans fuites mémoire

     Gestion des dates : time_t et <chrono>

     Raison : Standard C/C++, large compatibilité, fonctions de conversion intégrées

     Justification : Simplicité pour les calculs de dates (consultations, validité des prescriptions)

     Encapsulation stricte (private + getters/setters)

     Raison : Protection des données médicales sensibles (RGPD), validation centralisée

     Avantage : Cohérence des données, sécurité juridique

     Héritage pour les utilisateurs

     Raison : Évite la duplication de code, modélisation fidèle du domaine

     Avantage : Permissions hiérarchiques naturelles, extension facile

     Forward declarations (déclarations anticipées)

     Raison : Réduire les dépendances cycliques, accélérer la compilation

     Avantage : Compilation plus rapide, moins de couplage

     Enum classes pour les statuts

     Raison : Type-safe, évite les erreurs de comparaison, lisibilité

     Avantage : Compilateur détecte les erreurs, auto-documenté

     Conteneurs STL spécifiques

     vector<Prescription> : Raison - Accès rapide indexé, contigu en mémoire

     map<string, string> : Raison - Modifications de consultation (clé=champ, valeur=nouvelle)

     list<Consultation> : Raison - Insertions/suppressions fréquentes dans planning

     Gestion fichiers texte structurés

     Raison : Simplicité de débogage, lisibilité humaine, pas de dépendance externe

     Format : Ligne par objet, délimiteurs |

     Alternative rejetée : Base de données (trop lourde pour MVP)

     Include guards (#ifndef/#define)

     Raison : Prévention des inclusions multiples, standard C++ portable

     Fonctionnalités implémentées avec leurs technologies :

     Authentification : Hash MD5/SHA (via <openssl/md5.h>) - Raison : sécurité basique sans dépendance lourde

     CRUD Patients : Validation regex (<regex>) - Raison : formats emails, téléphones standardisés

     Consultations : map pour modifications - Raison : flexibilité (ajout champs sans changer signature)

     Prescriptions : time_t calculs - Raison : simplicité pour ajouter jours (secondes)

     Export CSV : <fstream> + formatage - Raison : interopérabilité avec Excel/autres logiciels

10. Difficultés rencontrées
    
11. perspectives


12. Conclusion



![alt text](4d0cbe08-5f2a-45c2-b38b-6b21035a2245.jpeg)

les jours possibless sont lundi, mardi, mercredi, jeudi, vendredi et les heures :
- 08h00 à 08h30
- 08h30 à 09h00
- 09h00 à 09h30
- 09h30 à 10h00
- 10h00 à 10h30
- 10h30 à 11h00
- 11h00 à 11h30
- 11h30 à 12h00
- 14h00 à 14h30
- 14h30 à 15h00
- 15h00 à 15h30
- 15h30 à 16h00
- 16h00 à 16h30
- 16h30 à 17h00
- 17h00 à 17h30
- 17h30 à 18h00