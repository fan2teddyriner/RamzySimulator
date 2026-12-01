"""Quatrième jeu d'évaluation : questions inédites non recopiées dans le corpus ni les repères."""
import eval_ramzy_ai as base
base.SAMPLES={
0: ['Ah te voilà, bonjour !','Coucou à toi RAMZY','Hey toi !'],
1: ['Est-ce que je discute avec une personne ?','Il y a un serveur derrière toi ?', 'Comment se fait-il que tu puisses répondre ?'],
2: ['Je peux faire quoi avec cet assistant ?', 'Comment utiliser tes capacités de conversation ?', 'Donne une notice pour comprendre cet outil'],
3: ['Je voudrais une synthèse de mon parcours de joueur','Raconte ma réussite dans cette simulation','Je suis arrivé à quel stade de ma vie professionnelle ?'],
4: ['De combien d euros puis-je disposer ?', 'Ma richesse personnelle est élevée ?','Il me reste des économies ?'],
5: ['Je veux faire le point côté studio', 'Ma compagnie de films est-elle rentable ?', 'Les dépenses du producteur sont-elles élevées ?'],
6: ['Je n arrive plus à être de bonne humeur', 'Je suis complètement démoralisé', 'Mon niveau de joie me préoccupe'],
7: ['Je me sens souffrant et fatigué','Faut-il que je vois un médecin dans le jeu ?', 'Que signifie ma jauge de santé ?'],
8: ['Je devrais aller voir mon épouse', 'Les liens avec mes enfants se dégradent', 'Je suis absent du foyer'],
9: ['Un contrat intéressant est disponible ?', 'Tu vois de nouvelles propositions de casting ?', 'Quel rôle me propose-t-on de jouer ?'],
10: ['Mon projet ciné a-t-il progressé ?', 'Où en est la série que je produis ?', 'Quand mon long-métrage sera-t-il terminé ?'],
11: ['Il me reste combien de cases dans le planning ?', 'Peux-tu regarder les tâches de cette semaine ?', 'Combien de points de travail puis-je encore utiliser ?'],
12: ['Quand arrive la rémunération des diffusions ?', 'Mes anciennes oeuvres génèrent elles des royalties ?', 'Quelles rentrées liées aux droits sur mes films ?'],
13: ['Quel pourcentage des électeurs vote pour moi ?', 'Comment faire campagne avant les élections ?', 'Je veux obtenir les parrainages nécessaires'],
14: ['Des cas d infection dans ma partie ?', 'Une nouvelle maladie contagieuse est apparue ?', 'Mon laboratoire avance sur un vaccin ?'],
15: ['Propose une action utile à faire aujourd hui', 'Que m indiques-tu de faire pour progresser ?', 'Choisis la bonne stratégie pour moi'],
16: ['Merci infiniment pour ta gentillesse','Très bien, bravo !','C est parfait merci'],
17: ['Fais moi rire avec une vanne de cinéma', 'As tu une blague rigolote ?', 'Je veux entendre une histoire amusante'],
18: ['Allez on se retrouve bientôt', 'Adieu l assistant', 'Je pars, à demain !'],
19: ['Tu pourrais me donner des détails ?', 'Vas-y, développe ce sujet', 'Pourquoi dis-tu cela ?'],
20: ['Apprends moi les bases du métier de réalisateur', 'Comment fabriquer un film de A à Z ?', 'Quelle méthode pour diriger les comédiens ?'],
21: ['Comment rendre mon histoire plus captivante ?', 'J écris un scénario et j ai besoin d aide', 'Je cherche un dialogue efficace entre personnages'],
22: ['Je veux programmer un petit logiciel', 'Explique ce que fait le processeur de mon ordinateur', 'Pourquoi mon programme Python plante ?'],
23: ['Comment la Lune tourne autour de la Terre ?', 'Parle moi de l empire romain', 'Quel auteur a écrit Notre-Dame de Paris ?'],
24: ['Mon anxiété monte et je panique', 'Je suis très stressé pour ce soir', 'J ai besoin de me détendre, je suis inquiet'],
25: ['De quoi te souviens-tu concernant nos discussions ?', 'Réaffiche les informations que je t ai confiées', 'Quelles préférences personnelles gardes-tu ?'],
26: ['Peux-tu commander un repas ?','Ma voiture a besoin d essence','Dis moi où se trouve ma maison','Combien coûte le cinéma ce soir dans ma ville ?','La grêle tombe dans mon jardin','Je cherche un livre de cuisine','Tu connais le score de Monaco contre Marseille ?', 'Peux-tu retrouver ma dernière facture de gaz ?', 'Combien d heures faut-il pour marcher à Lyon ?','J ai besoin d un réveil à six heures','Mon réveil ne sonne plus','La lampe est cassée','Le calendrier de décembre a trente et un jours','Aide moi à traduire un mot en coréen','J aimerais voir une carte de l Afrique'],
}
if __name__ == '__main__':
 import sys
 base.evaluate(sys.argv[1] if len(sys.argv)>1 else './guitest')
