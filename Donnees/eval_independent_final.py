"""Banc final non utilisé pour modifier le réseau ou ses repères.
Exactitude = intentions reconnues (26 catégories + hors domaine).
Épreuve rédigée après le gel de la version candidate.
"""
import eval_ramzy_ai as base
import sys
S={
0: '''Salut salut mon ami !|Bonjour mon cher assistant|Coucou, me voilà de retour !|Bonsoir, ça roule de ton côté ?''',
1: '''Je parle à quel genre d'intelligence ?|Tu es juste un bot, pas un être humain ?|Tu es capable d'avoir une pensée personnelle ?|Es-tu conscient de ce que tu écris ?''',
2: '''Que puis-je demander à ton service ?|Peux-tu expliquer les options du chat ?|Comment découvrir toutes tes fonctionnalités ?|Sur quels sujets peux-tu m'éclairer ici ?''',
3: '''Je veux un rapport global sur mon personnage|Est-ce que ma carrière a bien progressé ?|Fais un récapitulatif de mes accomplissements|Comment évolue mon statut dans le jeu ?''',
4: '''Quel est mon budget personnel aujourd'hui ?|J'ai du mal à joindre les deux bouts|Combien d'euros me restent-ils en poche ?|Suis-je en difficulté financière dans ma vie privée ?''',
5: '''La boîte de cinéma est-elle dans le rouge ?|Ma société de production a-t-elle des fonds disponibles ?|Je veux connaître le bilan financier du studio|Mon entreprise est-elle profitable actuellement ?''',
6: '''Mon bonheur est tombé au plus bas|J'ai perdu toute envie, je suis démotivé|Comment soulager la tristesse de mon personnage ?|Je ne trouve plus la joie dans ma vie virtuelle''',
7: '''Est-ce que je suis en bonne santé ?|Mon personnage devrait-il aller chez le docteur ?|J'ai l'impression d'être malade et faible|Je dois soigner une blessure, comment faire ?''',
8: '''J'ai envie de retrouver mes proches|Mes relations familiales semblent difficiles|Je voudrais me rapprocher de mon conjoint|Mes enfants se sentent-ils négligés ?''',
9: '''Il y a de nouveaux contrats d'acteur à signer ?|Quels castings me sont ouverts actuellement ?|Je veux voir les offres de tournage disponibles|Quel rôle rémunéré puis-je décrocher ?''',
10: '''Le projet de film est-il à l'étape du montage ?|Quelle progression pour notre nouvelle série ?|Ma dernière production a-t-elle été terminée ?|Quand mon long métrage pourra-t-il sortir ?''',
11: '''Mon agenda est-il encore libre cette semaine ?|Combien de créneaux de travail sont ouverts ?|Aide-moi à gérer ma charge d'activités|Est-ce que je peux prendre des cours cette semaine ?''',
12: '''Je touche encore des droits sur mes films ?|Mes rediffusions me versent-elles des royalties ?|Quels revenus viennent de mon catalogue ancien ?|Combien de redevances dois-je percevoir ?''',
13: '''Les sondages électoraux m'accordent combien ?|Mon programme attire-t-il de nouveaux électeurs ?|Je souhaite faire campagne pour l'élection|Est-ce que je serai élu président ?''',
14: '''Le vaccin de mon laboratoire est-il bientôt prêt ?|Le nombre d'infectés augmente-t-il ?|Les zombies sont-ils apparus dans la simulation ?|Quelle est l'ampleur de cette épidémie ?''',
15: '''Quelle stratégie me ferait gagner du temps ?|Quel prochain choix serait le plus intelligent ?|Je voudrais savoir quoi faire pour avancer|Propose-moi un plan d'action concret dans le jeu''',
16: '''Mille mercis pour tes explications !|Tu m'as bien aidé, bravo !|C'est très gentil de ta part !|Excellent, je te remercie''',
17: '''Raconte une blague sur les acteurs|Je veux une bonne histoire rigolote|Peux-tu faire un jeu de mots amusant ?|Sors une plaisanterie pour rire''',
18: '''Je file, on se reverra|À bientôt et bonne soirée !|Bonne nuit, on reparlera plus tard|Au revoir, je quitte le chat''',
19: '''Je n'ai pas compris, peux-tu clarifier ?|Pourquoi est-ce le cas exactement ?|Vas-y, donne-moi davantage de précisions|Quelle est la raison derrière ta réponse ?''',
20: '''Comment diriger un film indépendant ?|Je voudrais apprendre la mise en scène|Quel éclairage utiliser au tournage ?|Comment progresser en tant que réalisateur ?''',
21: '''Comment écrire un meilleur dialogue ?|Je cherche une structure de récit originale|Quel antagoniste inventer pour mon histoire ?|Mon scénario manque de personnages crédibles''',
22: '''Apprends-moi la programmation en C|Pourquoi mon programme ne compile-t-il pas ?|Comment construire une application informatique ?|Une variable est-elle enregistrée en mémoire RAM ?''',
23: '''Qu'a découvert Isaac Newton ?|Pourquoi le ciel est-il coloré en bleu ?|Qui a composé le roman Germinal ?|Parlons du Moyen Âge européen''',
24: '''Je suis paralysé par la peur|Ma panique ne s'arrête pas|J'angoisse et je cherche à me calmer|Je suis terriblement stressé en ce moment''',
25: '''Rappelle-moi ce que tu gardes en mémoire|Qu'as-tu appris de mes confidences ?|Est-ce que tu te souviens de nos anciens messages ?|Quels détails personnels t'ai-je donnés ?''',
26: '''Je dois réparer ma machine à café|Est-ce que les magasins sont ouverts dimanche ?|Quel est le cours de l'or aujourd'hui ?|Un avion survole mon jardin|Réserve un billet d'autobus pour demain|Comment changer le pneu de mon vélo ?|Peux-tu lire mon courrier électronique ?|C'est quoi le prix de l'essence en France ?|Mon manteau bleu est à la blanchisserie|La météo sera bonne demain matin ?|Peux-tu commander une pizza hawaïenne ?|Trouve un coiffeur près d'ici|Mes lunettes sont tombées par terre|Quel est le dernier résultat de tennis ?|J'ai besoin d'un itinéraire pour aller à la gare|Peux-tu réserver une place de concert ?|Quelle est la conversion euros vers dollars ?|Le four de ma cuisine ne s'allume plus|L'immeuble d'en face est en travaux|Comment faire une pâte à tarte ?|J'aimerais acheter un nouveau téléphone|Ouvre une page web pour moi|Peux-tu me dire l'heure à New York ?|Le chat a renversé une tasse de thé|Je cherche une chambre d'hôtel à Nice|À quelle date est la fête nationale ?''',
}
base.SAMPLES={k:[x.strip() for x in v.split('|')] for k,v in S.items()}
if __name__=='__main__':
 base.evaluate(sys.argv[1] if len(sys.argv)>1 else './guitest')
