"""Troisième échantillon de test avec formulations inédites pour contrôle final."""
import eval_ramzy_ai as ref
ref.SAMPLES = {
 0:['Coucou ça va ?', 'Salut mon petit robot','Bon matin l ordinateur','Hello, ça roule ?'],
 1:['Tu vis dans ce jeu ?','T es un personnage ou un programme ?','Qui te donne tes réponses ?','Tu es hébergé quelque part sur internet ?'],
 2:['J aimerais connaître tes compétences','Explique comment on peut se servir de toi','Comment peux tu me rendre service ?','Quel genre de réponses tu fournis ?'],
 3:['La carrière du joueur a-t-elle évolué ?','Un résumé des résultats pour voir','Comment je m en sors depuis le démarrage ?','Où en est mon niveau général ?'],
 4:['Est-ce que je peux m offrir un yacht ?','Je manque de liquidités et j ai peur','Quel est mon patrimoine en euros ?','Mes ressources personnelles sont suffisantes ?'],
 5:['Je veux analyser la santé économique de ma société','Est-ce que le studio brûle trop de cash ?','La firme de production a fait des bénéfices ?','Combien avons nous dans la caisse professionnelle ?'],
 6:['Il me faut retrouver le sourire','La joie n est plus au rendez vous','J ai un gros coup de blues','Mon humeur est devenue négative'],
 7:['Je me sens mal dans mon corps','Je suis très faible depuis plusieurs jours','L hospitalisation dure combien ?','Quelle est ma forme de santé ?'],
 8:['Mon époux et moi on ne se parle plus','Je ne vois jamais mes proches','Mes parents ont besoin de moi','Est-ce que ma famille est heureuse ?'],
 9:['Peut-on voir les candidatures reçues ?','Est-ce qu on m a proposé un nouveau boulot ?','Il reste des offres de rôle ?','Quels cachets possibles ?'],
10:['Notre nouvelle série est-elle toujours à la préparation ?','Le projet de film est il terminé ?','La post-production de mon dernier film ?','Je voudrais relancer une production maison'],
11:['Je ne pourrai pas tout faire cette semaine','Mon agenda est plein, non ?','Combien d actions supplémentaires cette semaine ?','Je veux suivre une formation de théâtre'],
12:['Droits de la télévision, ça rapporte quoi ?','Les royalties versées au total ?','Que deviennent mes rémunérations de rediffusion ?','La VOD rapporte des redevances ?'],
13:['L élection est pour bientôt ?','Je risque de perdre mon élection ?','Quels résultats pour ma candidature ?','Combien d électeurs me soutiennent ?'],
14:['Mon vaccin contre le virus avance ?','Que deviennent les infectés du laboratoire ?','Des zombies attaquent ils maintenant ?','Est ce que la pandémie a commencé ?'],
15:['Je ne sais vraiment pas quelle action prendre','Quelle démarche serait la plus maligne ?','Donne moi des pistes pour réussir','Faut il accepter un risque ou pas ?'],
16:['Super, t as assuré','Trop bien, merci beaucoup','Ta réponse m a été précieuse','Merci de t être renseigné'],
17:['Une bonne blague de producteur','Tu connais une vanne sur les acteurs ?','J ai envie de rigoler un bon coup','Balance une histoire marrante'],
18:['Ciao, à plus mon pote','A la revoyure','Je dois y aller à demain','On se reparle une autre fois'],
19:['Tu peux me détailler les causes ?','À quel point ?', 'Pourquoi ça alors ?', 'Tu pourrais développer ton explication ?'],
20:['Je veux me mettre à la réalisation','Comment diriger une équipe sur le plateau ?','À quoi sert un directeur de la photographie ?','Comment prendre une caméra et filmer ?'],
21:['Mon intrigue devrait être plus dramatique','Je vais rédiger un scénario de comédie','Comment améliorer l arc narratif de mon héros ?','Faut-il changer le dialogue du personnage ?'],
22:['Je cherche à développer des applications','Je suis débutant en programmation informatique','Comment fonctionne un réseau informatique ?','Quelle différence entre CPU et GPU ?'],
23:['Comment est née la Révolution française ?','Parle moi des premiers humains','Pourquoi les étoiles brillent elles ?','Qui a fondé Rome ?'],
24:['Je suis envahi par l anxiété','Je sens ma panique monter','Comment me détendre, je suis sous pression ?','Je commence à avoir peur'],
25:['Me souviens-tu de mes anciennes questions ?','Rappelle moi toutes mes notes personnelles','Quelles données as-tu gardées de notre échange ?','J avais confié quoi au robot ?'],
26:['Je vais acheter des pommes','Trouve un bon restaurant de sushis','Fais tomber de la neige en juillet','J ai oublié de payer la facture d électricité','Je veux acheter des baskets','Comment changer une roue crevée ?','Où trouver une épicerie ?','Peut-on voir mes dépenses à la banque en ligne ?','Le livre bleu est dans le coffre','Qui est le maire de Bordeaux maintenant ?','Est-ce que tu as du wifi ?','Mets une alarme pour dans une heure','Peux-tu rechercher le dernier train pour Lille ?','Je voudrais acheter du pain','Un nuage de poussière traverse la fenêtre'],
}
if __name__ == '__main__':
 import sys
 ref.evaluate(sys.argv[1] if len(sys.argv)>1 else './guitest')
