// Name: Brenden Thambipillai
// Student id: 300380770
//
// The Planting Synchronization Problem
//
import java.util.Random;
import java.util.concurrent.Semaphore;

public class Planting {
    public static void main(String args[]) {
        int i;
        // Create Student, TA, Professor threads
        TA ta = new TA();
        Professor prof = new Professor(ta);
        Student stdnt = new Student(ta);

        // Start the threads
        prof.start();
        ta.start();
        stdnt.start();

        // Wait for prof to call it quits
        try {
            prof.join();
        } catch (InterruptedException e) {}
        // Terminate the TA and Student Threads
        ta.interrupt();
        stdnt.interrupt();
    }
}

class Student extends Thread {
    TA ta;

    public Student(TA taThread) {
        ta = taThread;
    }

    public void run() {
        while (true) {
            // Constraint 3: Cannot get more than MAX holes ahead of TA
            // Use tryAcquire to detect if we actually have to wait
            if (!ta.maxHoles.tryAcquire()) {
                System.out.println(
                    "Student: Must wait for TA "
                        + ta.getMAX()
                        + " holes ahead"
                );
                try {
                    ta.maxHoles.acquire();
                } catch (InterruptedException e) {
                    break;
                }
            }

            // Constraint 4: Need the shovel to dig
            try {
                ta.shovel.acquire();
            } catch (InterruptedException e) {
                break;
            }
            System.out.println("Student: Got the shovel");

            // Time to dig hole
            try {
                sleep((int) (100 * Math.random()));
            } catch (Exception e) {
                break;
            }
            ta.incrHoleDug();
            System.out.println(
                "Student: Hole " + ta.getHoleDug() + " Dug"
            );

            System.out.println("Student: Letting go of the shovel");
            ta.shovel.release(); // Release the shovel

            // Constraint 1: Signal professor that an empty hole exists
            ta.emptyHoles.release();

            if (isInterrupted()) break;
        }
        System.out.println("Student is done");
    }
}

class TA extends Thread {
    private int holeFilledNum = 0;
    private int holePlantedNum = 0;
    private int holeDugNum = 0;
    private final int MAX = 5;

    // Semaphores
    Semaphore shovel = new Semaphore(1); // constraint 4: one shovel
    Semaphore emptyHoles = new Semaphore(0); // constraint 1: professor waits for empty hole
    Semaphore plantedHoles = new Semaphore(0); // constraint 2: TA waits for planted hole
    Semaphore maxHoles = new Semaphore(MAX); // constraint 3: student <= MAX ahead

    public int getMAX() {
        return (MAX);
    }

    public void incrHoleDug() {
        holeDugNum++;
    }

    public int getHoleDug() {
        return (holeDugNum);
    }

    public void incrHolePlanted() {
        holePlantedNum++;
    }

    public int getHolePlanted() {
        return (holePlantedNum);
    }

    public TA() {
        // Semaphores initialized at declaration above
    }

    public void run() {
        while (true) {
            // Constraint 2: Wait until at least one hole has been planted
            try {
                plantedHoles.acquire();
            } catch (InterruptedException e) {
                break;
            }

            // Constraint 4: Need the shovel to fill
            try {
                shovel.acquire();
            } catch (InterruptedException e) {
                break;
            }
            System.out.println("TA: Got the shovel");

            // Time to fill hole
            try {
                sleep((int) (100 * Math.random()));
            } catch (Exception e) {
                break;
            }
            holeFilledNum++;
            System.out.println(
                "TA: The hole " + holeFilledNum + " has been filled"
            );

            System.out.println("TA: Letting go of the shovel");
            shovel.release(); // Release the shovel

            // Constraint 3: TA filled a hole, so student can dig one more
            maxHoles.release();

            if (isInterrupted()) break;
        }
        System.out.println("TA is done");
    }
}

class Professor extends Thread {
    TA ta;

    public Professor(TA taThread) {
        ta = taThread;
    }

    public void run() {
        while (ta.getHolePlanted() <= 20) {
            // Constraint 1: Wait for at least one empty hole
            try {
                ta.emptyHoles.acquire();
            } catch (InterruptedException e) {
                break;
            }

            // Time to plant
            try {
                sleep((int) (50 * Math.random()));
            } catch (Exception e) {
                break;
            }
            ta.incrHolePlanted();
            System.out.println(
                "Professor: All be advised that I have completed planting hole "
                    + ta.getHolePlanted()
            );

            // Constraint 2: Signal TA that a planted hole is ready to fill
            ta.plantedHoles.release();
        }
        System.out.println(
            "Professeur: We have worked enough for today"
        );
    }
}