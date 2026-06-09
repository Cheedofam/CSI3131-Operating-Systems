import java.awt.*;     
import java.util.concurrent.ExecutorService;

/*-----------------------------------------------------------
 *
 * This is the component onto which the diagram is displayed
 *
 * ----------------------------------------------------------*/

public class MBCanvas extends Canvas {
    private MBGlobals mg;
    private ExecutorService thpool; // reference to the thread pool

    public MBCanvas(MBGlobals mGlob, ExecutorService pool) {
        mg = mGlob;
        thpool = pool;
        setSize(mg.pixeldim, mg.pixeldim);
    }

    public void paint(Graphics g) {
        g.setColor(Color.white);
        g.fillRect(0, 0, mg.pixeldim, mg.pixeldim);

        Rectangle nrect =
            new Rectangle(0, 0, mg.pixeldim, mg.pixeldim);
        findRectangles(nrect);
    }

    private void findRectangles(Rectangle mrect) {
        MBPaint mbp;
        Rectangle nrect;

        int maxi = mrect.x + mrect.width;
        int maxj = mrect.y + mrect.height;

        if ((maxi - mrect.x) <= mg.minBoxSize) {
            // CHANGED: submit MBPaint to thread pool
            mbp = new MBPaint(this, mg, mrect);
            thpool.execute(mbp);
            return;
        }

        int midw = mrect.width / 2;
        int wover = mrect.width % 2;
        int midh = mrect.height / 2;
        int hover = mrect.height % 2;

        nrect = new Rectangle(mrect.x, mrect.y, midw, midh);
        findRectangles(nrect);

        nrect =
            new Rectangle(mrect.x + midw, mrect.y, midw + wover, midh);
        findRectangles(nrect);

        nrect =
            new Rectangle(mrect.x, mrect.y + midh, midw, midh + hover);
        findRectangles(nrect);

        nrect = new Rectangle(
            mrect.x + midw, mrect.y + midh,
            midw + wover, midh + hover
        );
        findRectangles(nrect);
    }
}