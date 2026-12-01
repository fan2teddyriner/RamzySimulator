"""Second jeu de test réservé aux régressions, distinct du corpus d'entraînement.
Ne pas copier les formulations ci-dessous dans le corpus. Evaluation indicative.
"""
from eval_ramzy_ai import evaluate
import eval_ramzy_ai as ref
ref.SAMPLES = {
 0: ['Salut la compagnie','Yop, t es là ?','Bien le bonjour à vous','Bonsoir toi, ça gaze ?','Coucou RAMZY mon ami'],
 1: ['Tu t appelles comment, au juste ?','Est-ce un vrai humain qui me répond ?','Es tu branché à un serveur distant ?','Tu es codé en C, c est ça ?','Est-ce que tu peux réfléchir tout seul ?'],
 2: ['Quoi te demander, concrètement ?','Présente moi les choses que tu peux gérer','Où se trouve la liste des commandes ?','Tu peux être mon assistant ?','Peux-tu présenter tes services ?'],
 3: ['Tu pourrais dresser mon portrait de joueur ?','J ai bien évolué depuis le début ?','Peux-tu afficher le résumé de la partie ?','Quel bilan de carrière puis-je tirer ?','Où j en suis globalement ?'],
 4: ['Je touche combien en ce moment ?','Mon argent a-t-il augmenté ?','Mon compte perso est dans le rouge','J ai besoin de gagner davantage de sous','J ai plus une tune'],
 5: ['Je veux le bilan économique de mon studio','Le compte de ma boite va-t-il bien ?','Ma structure de production perd de l argent','Quelles dépenses professionnelles sont prévues ?','Mon entreprise audiovisuelle est déficitaire'],
 6: ['Le bonheur du personnage est très faible','Je suis à bout moralement','Ma déprime me ralentit','Comment rétablir ma joie de vivre dans la partie ?','Le joueur est très triste aujourd hui'],
 7: ['Je me sens mal physiquement','Y a-t-il un problème médical ?','Je dois prendre soin de ma santé','J ai mal au dos depuis hier','Le personnage a besoin de récupérer physiquement'],
 8: ['Ça fait longtemps que je n ai pas vu ma famille','Le couple se dispute','Les enfants veulent me voir','J aimerais être plus présent pour mon épouse','Ma vie de famille est en chute libre'],
 9: ['On m a contacté pour un nouveau rôle ?','Quel contrat dois-je accepter ?','Je suis demandé sur un casting','De nouvelles propositions de travail ?','Il y a un cachet intéressant actuellement ?'],
10: ['La production du nouveau court métrage avance ?','En quelle étape se trouve notre film ?','Mon tournage touche-t-il à sa fin ?','Je peux lancer un film dès maintenant ?','Quels projets faut-il encore finaliser ?'],
11: ['Combien de tâches cette semaine ?','Je n ai plus de points à dépenser','Mon planning du moment','Il me faut quelques séances de formation','Reste-t-il de la place dans l agenda ?'],
12: ['Montant des revenus de rediffusion ?','Les droits de diffusion sont versés quand ?','Estimation de mes royalties cette saison','Quel montant de redevances ai-je perçu ?','Les œuvres déjà sorties génèrent-elles des gains ?'],
13: ['Quand ont lieu les prochaines élections ?','Je veux présenter ma candidature à la présidentielle','Ma campagne dispose de combien de parrainages ?','Est-ce que les électeurs me soutiennent ?','Mes sondages se maintiennent ?'],
14: ['Peut-on contenir le foyer de contamination ?','Mon labo analyse un nouvel agent infectieux','Une épidémie risque de démarrer','Il faut stopper les zombies','J ai besoin de fabriquer un vaccin'],
15: ['Dis moi la meilleure chose à entreprendre','Tu me suggères quoi ?','Quelle option maximisera ma réussite ?','Sur quoi dois-je investir mon temps ?','Je prends quelle décision ?'],
16: ['Je te dis merci','Tu es très serviable','Merci mille fois, robot','Je suis satisfait de ton aide','Merci c était parfait'],
17: ['Fais une blague à ton boss','Tu peux me dire un truc marrant','C est l heure de raconter une vanne','Balance ton humour le plus absurde','J aimerais une histoire qui fait rire'],
18: ['Bon ben salut, on se recause','À bientôt mon assistant','Ciao, je m en vais','Bonne nuit on se retrouve demain','Je quitte la discussion'],
19: ['OK et alors ?','Oui mais comment ?','Et ça signifie quoi exactement ?','Je ne comprends pas, précise','Pour quelle cause ?'],
20: ['Je veux apprendre à tourner un film','Quelles sont les tâches du chef opérateur ?','Comment devenir metteur en scène ?','Un bon casting pour un court métrage','Les étapes du montage au cinéma'],
21: ['Le scénario manque de personnages','J ai besoin d une intrigue vraiment intense','Comment commencer l écriture de mon livre ?','On écrit comment un bon dialogue ?','Il faut trouver une meilleure chute pour mon histoire'],
22: ['J ai besoin de coder un logiciel','Comment marche la mémoire RAM ?','C est quoi un compilateur ?','Parlons de la carte mère et du processeur','Comment créer un script informatique ?'],
23: ['Qui était Jules César ?','Peux tu m expliquer le système solaire ?','Quelle est la capitale de l Argentine ?','Qu est-ce que la littérature romantique ?','Parle moi de la Révolution industrielle'],
24: ['J ai très peur de cette réunion','Je suis pris d angoisse','J ai la boule au ventre','Je panique à l idée de demain','Je dois réussir à me calmer'],
25: ['Récupère les infos que je t ai données','Rappelle moi mes dernières préférences','Qu est-ce que tu te rappelles ?','As tu conservé mes souvenirs de discussion ?','Qu as tu noté à propos de moi ?'],
26: ['Quelle heure est il demain à Londres ?','La cafetière fait du bruit','J ai besoin de vérifier mes emails','Fais moi une liste de courses','Mon frigo est en panne','Le jardin de mon voisin est fleuri','J aimerais savoir combien coûte une PS6','Peux-tu consulter le site de la SNCF ?','Comment nettoyer une poêle brûlée ?','Les voitures volantes existent elles ?','J ai mal à ma chaudière','J ai perdu mon vélo hier','Donne moi les dernières prévisions météorologiques','Tu peux m indiquer les horaires des trains ?','Quel est le meilleur restaurant du coin ?','Je veux réserver un vol pour Toronto','Il pleut beaucoup en automne','Le chien a mangé la télécommande','C est l anniversaire de mon cousin','Quelle est la recette des pâtes carbonara ?'],
}
if __name__=='__main__':
 import sys
 evaluate(sys.argv[1] if len(sys.argv)>1 else './guitest')
