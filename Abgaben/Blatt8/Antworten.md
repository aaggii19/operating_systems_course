# Übungsblatt 8

## Aufgabe 1

1. Nein, aktives Warten funktioniert nicht bei kooperativem Scheduling, da der Prozess die Kontrolle selbst abgeben muss und nicht einfach warten soll. So würde sich das System aufhängen.

2. Unter der Bedingung, dass Prozess a nur auf dem einen und Prozess b nur auf dem anderen Prozessor laufen wird diese Lösung funktionieren, da jeweils ein Prozessor aktiv Wartet, währen der andere Prozess seine kritische Region durchläuft. Selbst wenn die Prozessoren zwischendurch andere Prozesse gescheduled bekommen wird nichts schief gehen.  
Wenn jedoch jeder Prozessor je eine Kopie von beiden Prozessen besitzt, dann kann es Probleme geben, da dann immer auf beiden Prozessoren nur jewils die Prozesse a oder b laufen können und wenn der eine Prozessor dem anderen hinterher hinkt oder gerade bevor er critical_region() aufruft einen andern Prozess gescheduled bekommt, so kann es passieren, dass dann sowohl ein a, als auch ein b Prozess gleichzeitig in die kritische Sektion gehen.

3. Da user space threads innerhalb eines kernel space threads laufen können sie nicht gleichzeitig laufen, was jedoch eine Bedingung für das Prioritätsinversionsproblem ist. Somit kann dies nicht passieren, da wenn ein Prozess blockt, so sind die anderen user threads ebenfalls geblockt.

4. Ja, denn damit die Simulation eine mulit core cpu richtig simuliert muss sie auch abwechseln zwischen den cores, welche gerade simuliert werden, ansonsten wäre dies eine unzureichende Simulation.

5. Ja, dies ist ein Deadlock. Im Prinzip könne man sich das Problem so vorstellen, dass jedes Auto aktives Warten praktiziert, wobei darauf gewartet wird, dass das Auto rechts von ihnen wegfährt, was nie passieren wird unter diesen Umständen.

6. Die Spur würde diagonal werden, wenn unser System zwei Prozessorkerne besitzt und wir jedem einen Prozess geben, wodurch beide gleichzeitig CPU-Zeit bekommen und somit parallel Resourcen anfordern.

7. Jeder Prozess ist eine Dimension. Um die Resourcenspur für mehr als 3 Prozesse darzustellen müsse man eine Art Resourcenspur Matrix analog zu einer Scatterplot Matrix erstellen, in der pro Zelle zwei Prozesse verglichen werden.

8. Nein, hier kann es kein Deadlock geben, denn für einen der beiden Prozesse werden immer genügend Resourcen vorhanden sein. Am Beispiel des banker's algorithm gibt es hier nur safe states.

## Aufgabe 2

1. Es gäbe zwei Prozesse, welche gleichzeitig ein Dokument, welches von einem Scanner eingelesen wird, ausdrucken wollen. Es sind zwei Drucker vorhanden, wobei Drucker 1 der Standarddrucker ist, aber nur ein Scanner. Das Betriebssystem schedult zuerst Prozess A. Prozess A fragt nun Drucker 1 an und erhält diesen. Nun wird Prozess B geschedult und fragt den Scanner an und bekommt diesen. Nun wird Prozess A geschedult und beantragt Zugriff auf den Scanner, dieser ist aber an Prozess B vergeben und muss somit warten. Die Kontrolle geht zurück an Prozess B und fragt nach einem Drucker. Per Default wird der Standarddrucker angefragt. Gäbe es nur einen Drucker, so wäre es hier zu einem Deadlock gekommen. Es existiert jedoch noch ein zweiter Drucker auf den Prozess B ausweichen kann und somit kommt es hier nicht zu einem Deadlock, obwohl alle 4 Bedinungen für Deadlocks erfüllt sind:  

- Nur die Prozesse geben ihre Resourcen frei.

- Prozesse halten an vergebenen Resourcen fest, während sie weitere anfordern.

- Es besteht mutual exclusion zwischen den einzelnen Resourceninstanzen.

- Es besteht eine zirukläre Abhängigkeit zwischen den an die Prozesse vergebenen Resourcen.

2. Die Kriterien sind hinreichend und notwending, falls es keine alternativen Resourcen gibt, welche genutzt werden können, im Falle eines Deadlocks. Alternative Resourcen können weitere Resourceninstanzen oder unterschiedliche Resourcen sein, welche für die Erfüllung der Aufgabe allenfalls genutzt werden können.

## Aufgabe 3

1. T(61) = 0.01 + 0.99/61 = 0.0262  
S = 1/0.0262 = 38.168  
Das Programm kann um den Faktor 38 mit 61 CPUs beschleunigt werden.

2. Wenn N gegen unendlich konvergiert, so konvergiert der Teil (T-B)/N von T(N) gegen 0. Somit ist der limitierende Faktor die sequenzielle Laufzeit. Der Speedup konvergiert somit gegen den Faktor 100.

3. T(N) = B + C*N + (T-B)/N  
Die Kommunikationskosten skalieren mit der Anzahl der Prozessoren.

4. Für C1 erreichen wir den maximalen Speedup bei 100 Prozessoren, wobei dieser dem Faktor 47.64 entspricht.  
Für C2 erreichen wir den maximalen Speedup bei 999 Prozessoren (gemäss wolfram alpha), wobei dieser dem Faktor 112.274 entspricht.

5. ![C1, C2 graph](graph.png)

6. Die Performance von C1 nimmt verglichen zu C2 relativ schnell wieder ab bei mehr verwendeten Prozessoren. Bei C1 liegt bei der zehnfachen Anzahl der optimalen Prozessoren nurnoch ein Speedup um den Faktor 10 vor, währen der Speedup bei zehnfacher Anzahl Prozessoren bei C2 immernoch den Faktor 97 beträgt.

## Aufgabe 4

1. In total wird bei geradem n der wert n/2 mal dekrementiert und n/2 mal inkrementiert, wodurch sich der wert von total_count am Schluss nicht geändert hat. Im Falle, dass n ungerade ist, so wird schlussendlich eins zu total_count addiert.
Da total_count nicht inizialisiert wurde kann man keine genaue Zahl nennen, welche in ihr stehen wird.

2. Je nach Scheduling der Threads kann es passieren, dass mehr als einmal der gleiche Wert bei count ausgelesen wird und dementsprechend unausgeglichen inkrementiert bzw. dekrementiert wird. Es wird also unvorhersehbar wie sich der Wert von total_count verändert.

3. Mit einer Semaphore würde der Code im wesentlichen so aussehen, vorrausgesetzt die Threads rufen bloss total(void) auf und die Variablen oberhalb werden geshared.  
![Semaphore](code.png)