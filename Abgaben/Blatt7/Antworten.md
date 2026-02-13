# Übungsblatt 6

## Aufgabe 1

1. Der Entwickler kann virtuelle Instanzen erstellen und seinen Code auf jener Instanz laufen lassen, z.B. wenn er etwas für ein anderes Betriebssystem programmiert wie einen Server.

2. Befehle, die auf die ALU zugreifen sind nicht sensitiv nach Popek & Goldberg.

3. Privilegierte Befehle sind Befehle, welche einen Trap auslösen, wenn sie im User mode ausgeführt werden.

4. Ja ein Hypervisor kann dies. Er macht das indem er jedem Betriebssystem einen Teil z.B. ein File intern auf einer Partition. Die Instanz sieht dann quasi den Inhalt dieses Files als ihre eigene Partition. Ein Grund weshalb das möglich gemacht wurde ist, dass als neue Typen von Harddrives heraus kamen wollte man das Betriebssystem nicht umprogrammieren um diese auch verwenden zu können, sondern man programmierte den Hypervisor so, dass er der Instanz ein älteres Festplattenmodell vorgaukelte und dessen Treiber benutzte um die gegebenen Befehle nachher auf die korrekten Anweisungen an die tatsächliche Hardware zu übersetzen.

5. Wenn eine virtuelle Instanz einen Kontext Switch macht, so werden einige Clock Cycles vergehen bis dies volzogen worden ist. Mit binary translation können diese langsamen Instruktionen ersetzt werden durch billigere Calls an den Hypervisor. Z.B. wenn die virtuelle Instanz interrupts deaktivieren will, dann geht es schneller wenn statt des Context Switches stattdessen der Hypervisor eine Flag setzt in der Datenstruktur des virtuellen CPUs.

6. Wenn mehrere virtuelle Instanzen den Speicher verändern, so ist es sehr kompliziert im Hypervisor mitzuverfolgen welche pages von welcher Instanz beschrieben werden. Der Hypervisor benötigt hierfür für jede Instanz einen shadow page table. Aber die Krux ist, dass jede Instanz ihren eigenen page table durch User Level Instruktionen verändern kann und der Hypervisor so nichts von den Änderungen mitbekommt, die er eigentlich in dem jeweiligen shadow page table ebenfalls aktualisieren muss.  
Die Lösungen zu diesem Problem sind leider nicht sonderlich effizient, da immer viele page faults auftreten.

7. Der Hypervisor muss prüfen, ob die Page im Hauptspeicher bereits von einer anderen virtuellen Instanz benutzt wird. Ist dies der Fall, so muss er einen shadow page table erstellen und alle weiteren ausgelagerten Pages dieser Instanz dementsprechend an anderen Stellen speichern, als die, die die Instanz eigentlich sieht.

8. Der Hypervisor hat keine Informationen darüber wie die virtuelle Instanz mit ihrem Page Replacement verfährt. Im Falle, dass mehr RAM über alle Instanzen verteilt ist, als tatsächlich vorhanden ist und nun eine Instanz aber mehr benötigt, so kann durch ballooning eine andere Instanz dazu gezwungen werden einige ihrer Pages in den Hauptspeicher zu schreiben. Dies ist effizienter, als wenn der Hypervisor dies entscheidet, da falls er die falsche Page auswählt und die Instanz diese wieder benötigt nur um sie von sich aus jetzt in den Hauptspeicher zu schreiben, dann entstehen so unnötige Page Faults. Balloon Treiber können sich vergrössern um mehr RAM einer Instanz zu besetzen und so diese Instanz dazu zu zwingen Pages auszulagern. Analog können Balloon Treiber auch schrumpfen.

## Aufgabe 2

1. int * const p1; deklariert einen konstanten Pointer auf die Variable p1 vom Typ int.

2. int const * p2; deklariert einen Pointer auf die konstante Variable p2 vom Typ int.

3. int (*p3)[3]; deklariert einen Pointer p3 auf ein int array der Länge 3.

4. float f1(int const * p); deklariert eine Funktion mit Rückgabetyp float und einen Funktionsparameter von einem Pointer p, welcher auf einen konstanten int wert zeigt.

5. Mit der f2 Funktion übergibt man einen konstanten Pointer p auf einen int. Hiermit wird also auf eine spezifische Speicherstelle verwiesen, an welcher sich der Wert zwar ändern kann, jedoch nicht die verweisung. Dies kann sinnvoll sein, wenn man nicht will, dass von der Funktion aus über p auf benachbarte Speicherzellen zugegriffen werden soll.

6. Wenn wir f("Hello world!") verwenden, dann wird nur das H durch ein x ausgetauscht, und nicht das gesamte "Hello world!".

7. int *[3] func();

8. size_t (*fp)() = &func;