# Übungsblatt 6

## Aufgabe 1

1. Die Behandlung der Page Faults ist das Problem, da die Pages in einer linked list verwaltet werden. Es muss bei jedem Zugriff auf eine Page diese erstmal in der Liste gefunden werden, gelöscht und an den Anfang der Liste gesetzt werden, was sehr aufwendig ist. Wird auf eine Addresse zugegriffen, welche nicht geladen ist, so muss die komplette Liste durchlaufen werden und erst dann wenn die gesuchte Page nicht gefunden wurde wird der Page Fault ausgelöst. Insgesamt ist der LRU Algorithmus somit eher langsamer wenn er, wie im klassischen Fall eine Liste zur Verwaltung verwendet, was problematisch für seine Realisierung ist.

2. Approximationen sind der Not-Recently-Used Algorithmus und der Non-Frequently-Used Algorithmus.

3. Die grösse der Pages muss richtig gewält sein um das richtige Verhältnis zwischen Speicherverschwendung im TLB durch zu kleine Pages und im Arbeitsspeicher durch zu grosse zu finden. Eine andere Herausforderung ist, dass Speicherplatz gespart werden soll, sollten zwei Prozesse auf die gleiche Page zugreifen. Dieses Konzept der Shared Pages kann aber für gewöhnlich nur bei read-only Pages realisiert werden, und auch da gibt es noch Dinge die zu beachten sind, z.B. wenn ein Prozess durch den Scheduler aus dem Speicher geladen wird samt seiner Pages, aber ein anderer Prozess ebenfalls auf diese zugreift, so gäbe es eine grosse Menge an Page Faults als Folge.

4. Prozesse sollten wenn möglich auf nicht auf zu vielen verschiedenen Pages herumspringen. Solange die meisten Speicherzugriffe auf Pages sind, welche noch im TLB zwischengespeichert sind, so muss nicht eine erneute Umrechnung stattfinden.

5. Resourcen werden gespart, weil jede virtuelle Instanz keine Kopie des kompletten Betriebssytems benötigt, sondern nur die User spezifischen. Die Dateien welche für die Funktion des Betriebssytems benötigt werden können zwischen den Instanzen geteilt werden.
Ausserdem werden Kosten gespart, da die virtuellen Instanzen auch weniger Leistung benötigen und so mehrere auf einer Hardware laufen können.
Ein Vorteil ist auch, dass die Sicherheit verbessert ist, da die Instanzen eigene Home-Verzeichnisse besitzen und keinerlei Rechte für den Zugriff auf fremde Verzeichnisse besitzen. Und im Falle von Malware ist es sehr viel wahrscheinlicher, dass die Malware nicht darauf programmiert wurde den Host sondern bloss die virtuelle Instanz anzugreifen über die sie überhaupt auf den Rechner gekommen ist. In diesem Fall ist dem schnell Abhilfe getan durch resetten der Instanz auf das letzte (saubere) Backup.

6. Ein World Switch ist ein Kontrollwechsel zwischen virtueller Instanz und dem Host gemeint.

7. Zwischen Containern und Hardware läuft noch ein spezielleres Betriebssytem, welches Funkionen zum Management der Conainer zur Verfügung stellen muss und welches die Container über virtuellen Speicher voneinander trennt. Bei Virtualisierung ist diese Trennung insofern simpler bereitgestellt, da auf jeder Instanz auch ein eigenes Betriebssystem läuft, was bei Containern nicht der Fall ist.  
Ein weiterer Unterschied ist, dass Container sehr viel weniger Overhead und damit mehr Performance aufweisen, als virtuelle Instanzen, somit können mehr Container gleichzeitig auf derselben Hardware laufen verglichen mit VMs.

8. Hardwarebasierte Virtualisierung funkioniert mit Hypervisors und hat somit einen verhältnismässig grossen Overhead verglichen mit Softwarebasierter Virtualisierung. Wenn die softwarebasierte Variante nun besonders gut optimiert ist und die hardwarebasierte die nicht erlaubt, dass die Kernel Befehle im User Space der virtuellen Instanzen ausgeführt werden, dann kann es passieren, dass die Harwarelösung langsamer ist.

## Aufgabe 2

1. Es ist möglich, dass der Befehl das Wort zu laden in zwei Teilen auf zwei verschiedenen Pages liegt. Desweiteren ist es möglich, dass das zu ladende Wort wiederum auf zwei verschiedenen Pages zu finden ist. Wenn keine dieser Pages geladen war, so resultiert dies in 4 Page Faults.

2. 8KiB werden durch 16 Bit dargestellt, somit bleiben von den 48 Addressbits noch 32 Bit für Page Nummern übrig. Also enthält der lineare einstufige Page Table 4'294'967'296 Einträge.

3. Das Rechensystem verfügt über 16 Pages, da 64KiB / 4KiB = 16.  
Der Programmcode ist 32KiB gross und benötigt somit 8 Pages.  
Die Daten des Prozesses sind um 2 Byte grösser als 16KiB und benötigen somit 4 volle und eine praktisch leere Page um geladen zu werden, somit 5 Pages.  
Der Stack ist um 512 Byte kleiner als 16 KiB und benötigt somit 4 Pages.  
Fazit: Dieser Prozess passt nicht in den Addressraum, da er 17 Pages benötigen würde aber bloss 16 zur Verfügung stehen.

4. Mit einer Page Grösse von 512 Byte besteht der Addressraum aus 128 Pages.  
Der Programmcode benötigt 64 Pages, die Daten 33 Pages und der Stack 31 Pages, da wie in 3. erwähnt der Stack um 512 Byte kleine als 16 KiB gross ist.  
Fazit: Bei einer Page grösse von 512 Byte braucht der Prozess genau alle 128 Pages des Addressraums um als ganzes in den Addressraum zu passen.

## Aufgabe 3

1. FIFO ersetzt als erstes Page Nummer 2, da FIFO lediglich auf die Ladezeit achtet.

2. Second Chance sieht sich zunächst Page 2 an, da das R-Bit gesetzt ist wird es nun zurückgesetzt und die Ladezeit wird auf die aktuelle Zeit gesetzt. Als nächstes wird Page 3 angeschaut und da das R-Bit auch gesetzt ist wird wie mit Page 2 verfahren. Nun wird Page 0 angeschaut. Weil bei Page 0 das R-Bit nicht gesetzt ist wird Page 0 ausgewechselt.

3. Die Reihenfolge in der LRU Liste ist 2, 3, 0, 1 aufgrund der letzten Zugriffe. Die Page am Ende der Liste wird ersetzt, also Page 1.

4. NRU teilt die geladenen Pages in 4 Klassen ein, anhand ihrer R- und M-Bits, wobei R-Bits wertvoller als M-Bits sind. NRU geht von den am wenigsten wertvollen zu den wertvollsten Klassen durch bis es das erste Mal eine Page findet und wechselt diese aus. Somit wird hier Page 0 ausgewechselt, da hier weder das R-, noch das M-Bit gesetzt sind.

## Aufgabe 4

Der Output ist:  
1  (erste Zeile, erste Spalte)  
1  (a[0][0] äquivalent zu **a, da a auf den Anfang des 2D Arrays zeigt.)  
2  (erste Zeile, erste Spalte + 1, also 1 + 1 = 2)  
3  (Der Pointer, der auf die verschiedenen Subarrays als ganzes zeigt wird um 1 erhöht und zeigt somit auf die 3, bevor doppelt dereferenziert wird.)  
3  (a[0] + 1 ist hat den gleichen Effekt wie a[1], zeigt also auf das zweite Subarray.  Nun wird noch der Addressoperator & gebraucht, weil a[0] bereits eine dereferenzierung ist und man sonst eine Dereferenzierung zu viel ausserhalb der Klammer hätte.)  
4  (Durch a + 2 wird der Arraypointer zu Anfang auf das dritte Subarray verschoben, dann wird auf der "doppel" Pointer a auf einen int Pointer gecastet, worduch er quasi einmal dereferenziert wurde. Nun wird der Pointer, welcher auf die Addresse der 5 zeigt um Eins nach links verschoben und zeigt nun auf die 4. Zu guter letzt wird der Pointer dereferenziert und die 4 wird geprintet.)  
