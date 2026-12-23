cd(fileparts(mfilename('fullpath')))
% trace le resultat du mode interactif (fichier vs)
vs = load('vs');
plot(vs(:,1)*1e9,vs(:,2),'b',vs(:,1)*1e9,vs(:,3),'r')
legend('ve','vs')
xlabel('t (ns)')
ylabel('tension (V)')
title('reponse du circuit')
grid on
