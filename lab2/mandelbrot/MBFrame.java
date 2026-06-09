import javax.swing.*;     
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

/*-------------------------------------------------
 * Set up a simple frame for displaying
 * MBCanvas object
 * ------------------------------------------------*/
public class MBFrame extends JFrame {
    private MBCanvas cv;

    public MBFrame(
        double ucx, double ucy,
        double bxdim,
        int pixeldim,
        int minBxSize
    ) {
        setTitle("Mandlebrot Diagram");
        setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);

        MBGlobals mg =
            new MBGlobals(ucx, ucy, bxdim / pixeldim, pixeldim, minBxSize);

        // Create the thread pool
        ExecutorService thpool = Executors.newFixedThreadPool(20);

        // Pass the pool to MBCanvas
        add(new MBCanvas(mg, thpool));
        pack();
        setResizable(false);
        setVisible(true);
    }
}