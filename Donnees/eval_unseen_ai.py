"""Échantillon indépendant final : ne pas modifier les listes d'exemples ou repères en fonction du résultat.
Mesure de reconnaissance d'intentions, pas une évaluation de génération libre de texte.
"""
import eval_ramzy_ai as ev

ev.SAMPLES = {
0:['Bonjour, tu es prêt ?', 'Slt, assistant virtuel !'],
1:['Derrière cet écran est-ce que je parle à une machine ?', 'Tu disposes de ta propre conscience ?'],
2:['Donne moi ton manuel pour commencer', 'Je peux te poser quel type de question ?'],
3:['Un état de ma réussite dans le simulateur ?', 'Affiche un récap de ma carrière'],
4:['Je veux connaître les sommes sur mon compte courant', 'La situation de mes économies est-elle mauvaise ?'],
5:['Le compte de ma société de production affiche quoi ?', 'Ma maison de cinéma a-t-elle des problèmes de trésorerie ?'],
6:['Je suis très mal dans ma tête', 'Comment retrouver un peu de bonheur ?'],
7:['Comment va mon corps ?', 'Il y a un problème de santé physique ?'],
8:['Je devrais être avec mes proches', 'Mon conjoint et mes enfants m attendent'],
9:['Mon agent a-t-il reçu des propositions de casting ?', 'Que vaut le meilleur contrat que je peux accepter ?'],
10:['Je voudrais voir l avancement de mon film','Notre série en production se termine quand ?'],
11:['Quels points sont encore disponibles pour la semaine ?', 'Organise mon calendrier de travail'],
12:['Reste-t-il des revenus liés à mes rediffusions ?', 'Les droits d exploitation des anciens films ?'],
13:['Ma popularité dans les urnes est elle bonne ?', 'Comment gagner les élections à la présidentielle ?'],
14:['Une contamination a-t-elle été détectée ?', 'Le laboratoire scientifique peut-il sauver les malades infectés ?'],
15:['Quelle solution dois-je privilégier pour avancer ?', 'Recommande moi un choix judicieux dans ma partie'],
16:['C est vraiment gentil de m aider !', 'Je te remercie chaleureusement'],
17:['Je souhaite une petite plaisanterie', 'Une vanne absurde sur le tournage !'],
18:['Bye on reparlera plus tard', 'Au revoir et à la prochaine !'],
19:['Tu peux reformuler et préciser ?', 'Quelles sont les raisons de ce que tu dis ?'],
20:['Quelles techniques pour filmer en intérieur ?', 'Je veux comprendre le métier de directeur de cinéma'],
21:['Aide moi à construire mon histoire', 'Comment renforcer un personnage dans un script ?'],
22:['Explique la différence entre programme et processus', 'C est quoi une base de données en informatique ?'],
23:['Quel philosophe a écrit le Banquet ?', 'Parlons des rois de France du Moyen Âge'],
24:['Je suis pris par la peur et le stress', 'Je me sens très inquiet en ce moment'],
25:['Que m as tu entendu dire les fois précédentes ?', 'Qu as-tu appris de mes dernières conversations ?'],
26:['Pourrais tu appeler un taxi ?', 'Je regarde un match de football','Mon réfrigérateur est cassé','Trouve moi une place de concert','Un hérisson traverse la rue','Quel est le prix d un téléphone neuf ?', 'Tu sais convertir des euros en dollars ?', 'Le bus arrive dans une heure', 'Comment nettoyer mes chaussures ?', 'Peux-tu envoyer une photo ?', 'Comment est la météo à Bruxelles ?', 'Cuisiner une soupe aux légumes', 'La piscine est fermée le lundi','Peux-tu m ouvrir mon compte Nickel ?', 'Mon canapé est bleu'],
}
if __name__ == '__main__':
 import sys
 ev.evaluate(sys.argv[1] if len(sys.argv)>1 else './guitest')
