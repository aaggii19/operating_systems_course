# Übungsblatt 2 Gabriel Aguirre

## Aufgabe 1

1. Bei kooperativem Scheduling müssen andere Prozesse darauf warten, dass der aktuell laufende Prozess die Resourcen und den CPU frei gibt, bevor ein anderer an der Reihe ist.
Bei präemtivem Scheduling wird dem aktuell laufendem Prozess gemäss verschiedener Kriterien irgendwann die Kontrolle entzogen und einem anderen Prozess übergeben.

2. Wenn ein Prozess, welcher sehr lange nicht die Resourcen nicht abgibt an der Reihe ist und aber ein dringender Prozess ansteht, so kann man bei kooperativem Scheduling nichts tun ausser warten, dass der lange laufende Prozesse wieder die Kontrolle abgibt.

3. Man muss von allen Prozessen wissen, wie lange sie brauchen werden bis jeweils jeder abgearbeitet ist.

4. Sinnvoller ist in diesem Fall ein grosses Zeitquantum, da hierbei seltener ein Prozess gestoppt werden muss und somit seltener wieder in der Zukunft geladen werden muss.

## Aufgabe 2

1. Wenn ein Prozess mehrfach in der Liste vorkommt, dann wird er auch mehrfach gescheduled pro Listendurchlauf und bekommt somit mehr CPU Zeit als andere Prozesse, die seltener in der Liste vorkommen. Problematisch wird dies wenn dadurch ein lange laufender Prozess viel zu oft dran kommt und die anderen wartenden Prozesse dadurch dann kaum. Im Extremfall kommen dann gar keine anderen Prozesse mehr dran und es liegt Starvation vor.

2. Mit Round-Robin-Scheduling kann dies nicht auftreten. Prozess L wird Rechenzeit kriegen wenn das Quantum von H abgelaufen ist. Solange Prozess H nicht mit unfairen Mitteln, wie in Aufgabe 2.1 besprochen, versucht sich mehr Rechenzeit zu verschaffen gibt es keine Endlosschleife.

## Aufgabe 3

1. Wenn Q > T, so gilt, dass im Schnitt nie ein vorzeitiger Kontextwechsel geschehen wird, somit ist die CPU-Effizienz: T/T+S

2. Für den Fall S < Q < T muss im Schnitt Für jedes T T/Q mal ein Kontextwechsel geschehen. Dies muss noch mit der Kontextwechselzeit S multipliziert werden. S\*T/Q kann nun anstelle des S aus Aufgabe 3.1 eingefügt werden, somit erhalten wir für die CPU-Effizienz: T/(T + S\*T/Q)

3. Für Q = S nehmen wir die Formel aus 3.2 und ersetzen S mit Q, somit erhalten wir: T/(T + Q\*T/Q) = T/((Q\*T + Q\*T)/Q) = Q\*T/2\*Q\*T = 1/2

4. Wenn Q gegen 0 geht, so geht die Rechenzeit gegen undendlich, da keine Rechenoperationen mehr durchgeführt werden können.

[Referenz](https://gateoverflow.in/170468/cpu-efficiency-in-round-robin-algorithm)


## Aufgabe 4

1. Da wir wegen des fehlenden Quantums annehmen sollen, dass die Prozesse "parallel" abgearbeitet werden (siehe Discord Channel #bs) gibt es eine Wartezeit von 0 für jeden Prozess.
Somit ergibt sich eine durchschnittliche Prozessdurchlaufzeit von: (10 + 6 + 2 + 4 + 8)/5 = 6

2. Gemäss der Prioritäten werden die Prozesse in der Reihenfolge D,C,A,E,B gescheduled.
Somit ergibt sich die durchschnittliche Prozessdurchlaufzeit: (D + (D+C) + (D+C+A) + (D+C+A+E) + (D+C+A+E+B)) / 5 = (4 + 6 + 16 + 24 + 30) / 5 = 16


3. Gemäss gegebener Ankunftsriehenfolge ergibt sich: (10 + 16 + 18 + 22 + 30) / 5 = 19,2 als durchschnittliche Prozessdurchlaufzeit.

4. Die Reihenfolge für Shortest-Job-First-Scheduling ist C,D,B,E,A. Hieraus ergibt sich die druchschnittliche Prozessdurchlaufzeit: (2 + 6 + 12 + 20 + 30) / 5 = 14

## Aufgabe 5
Beim Ausführen geschieht ein segmentation fault. Dies liegt daran, dass es zu einem Stack Overflow gekommen ist, da das Array lokal 1 Gibibyte an Speicher reservieren wollte und der Stack aber nicht so viel Speicher vom Betriebssystem zur Verfügung gekriegt hat, somit wollte das Array auf einnm unerlaubten Teil des Programmspeichers zugreifen.

## Aufgabe 7

1. Da bei SJF-Scheduling immer zuerst die kürzesten Prozesse abgearbeitet werden erhöht sich auch die Wartezeit für alle nachfolgenden Prozesse nur so minimal wie möglich. Dadurch wird die Summe der einzelnen Durchlaufzeiten minimal.

2. |Prozess |Laufzeit |
|:--- |:--- |
|A |3 |
|B |5 |
|C |7 |
  
Ankunft nach SJF ist A,B,C mit durschnittlicher Durchlaufzeit von (3+8+15)
/3 = 8.7  
Wenn man jetzt schon bloss A mit B in der Ankunftsreihenfolge vertauscht so erhält man (5+8+15)/3 = 9.3