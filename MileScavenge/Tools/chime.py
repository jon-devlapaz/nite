import wave, math,struct
for n,d,tones in [('Filament',1.6,[1090,1811,2960]),('Alarm',.48,[1680]),('Pack',.19,[350,524])]:
 with wave.open('SourceArt/'+n+'.wav','wb') as f:
  f.setparams((1,2,44100,0,'NONE','NONE'))
  for i in range(int(d*44100)):
   t=i/44100
   if n=='Alarm':t=t%.24
   v=sum(math.sin(t*math.tau*k)*math.exp(-6*t/d) for k in tones)*min(1,t*300)
   f.writeframesraw(struct.pack('<h',int(8500*v)))
