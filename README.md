# Cassage de message par la méthode brute "brute force" en OpenMP

## Cadre

Ce projet a été réalisé en 2024 en 1ere année de master de sécurité informatique Cryptis dans le cadre de l'UE Parallélisme et Applications encadrée par Mr Pierre-François Bonnefoi (l'énoncé du projet peut être trouvé à l'adresse p-fb.net). 

## Présentation

La problématique du cassage des mots de passe par la méthode « brute force », c-à-d trouver le mot de
passe par une recherche plus ou moins exhaustive des différents mots de passe possibles, est essentielle
dans l’administration d’un système : l’administrateur doit surveiller régulièrement le système dont il est le responsable de la sécurité afin
de découvrir les mots de passe « faibles ». 
Un mot de passe est dit « faible », s’il est facilement « devinable » sans avoir forcément à connaître
l’utilisateur auquel il est associé (inutile de faire du « Social Engineering »).

## Fonctionnement

On utilise la méthode suivante pour la gestion des accès à une machine :
- l’utilisateur qui veut se connecter saisie un couple « login/mot de passe »,
- le mot de passe subit une fonction de « transformation » qui donne un résultat,
- ce résultat est comparé à une valeur enregistrée dans le système de gestion d’accès, 
    - si le résultat est identique à la valeur enregistrée : la connexion est acceptée,   
    - si le résultat est différent : la connexion échoue.
 
La fonction de « transformation » est la suivante : 
- on choisit une valeur entière 𝑖 entre 1 et 5 -> cette valeur configure le système : toutes les utilisations de
la fonction de transformation dans le même système utilisent la même valeur.
- on utilise le mot de passe entré par l’utilisateur et on calcule une « chaîne de hachés » ;
Exemple avec *i* = 5 :
  - valeur initiale = mot de passe entré
  - valeur haché_1 = hash_md5(valeur initiale)
  - valeur haché_2 = hash_md5(valeur haché_1)
  - valeur haché_3 = hash_md5(valeur haché_2)
  - valeur haché_4 = hash_md5(valeur haché_3)
  - résultat = hash_md5(valeur haché_4)

Le résultat est :
- enregistré dans un fichier lors de la définition initiale du mot de passe de l’utilisateur, 
- recalculé et comparé à la version enregistrée lors d’une tentative de connexion de l’utilisateur.

## Utilisation de la méthode « brute force » dans le contexte d’implémentation

La méthode « brute force » va être utilisée :
- une première fois pour la recherche de la valeur 𝑖 associée à chaque système : *recherche des 3 mots de passe les plus fréquents dans le fichier complet de mot de passe d’un système
avec les différentes valeurs possibles de i*
- une seconde fois pour la recherche du mot de passe de l’administrateur de chaque système : *recherche de tous les mots de passes les plus fréquents en considérant uniquement le premier mot
de passe contenu dans le fichier du système (= mdp administrateur)*

**Remarque** : Dans le cadre de ce projet, j'ai utilisé un module de calcul de hash avec la méthode MD5 implémentée par Christophe Devine (c.devine@cr0.net) constitué des fichiers
md5.c et md5.h.
