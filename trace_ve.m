cd(fileparts(mfilename('fullpath')))
ve = load('ve');
plot(ve(:,1)*1e9,ve(:,2),'b')
legend('ve')
xlabel('t (ns)')
ylabel('ve (V)')
axis tight
grid on
title('source ve(t)')
