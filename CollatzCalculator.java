import java.util.concurrent.*;
import java.util.concurrent.atomic.AtomicLong;

public class CollatzCalculator {
    
    private static long calculateCollatzSteps(long number) {
        long steps = 0;
        long current = number;
        
        while (current != 1) {
            if (current % 2 == 0) {
                current = current / 2;
            } else {
                current = 3 * current + 1;
            }
            steps++;
        }
        
        return steps;
    }
    
    public static void main(String[] args) throws InterruptedException {
        final int MAX_NUMBER = 10_000_000;
        
        System.out.println("=== Collatz Conjecture Calculator ===");
        System.out.println("Calculating for numbers 1 to " + MAX_NUMBER);
        System.out.println();
        
        int threadCount;
        if (args.length > 0) {
            threadCount = Integer.parseInt(args[0]);
            System.out.println("Using " + threadCount + " threads (manual)");
        } else {
            threadCount = Runtime.getRuntime().availableProcessors();
            System.out.println("Using " + threadCount + " threads (auto-detected)");
        }
        
        System.out.println();
        System.out.println("Starting calculations...");
        
        long startTime = System.currentTimeMillis();
        
        ExecutorService executor = Executors.newFixedThreadPool(threadCount);
        
        AtomicLong totalSteps = new AtomicLong(0);
        CountDownLatch latch = new CountDownLatch(MAX_NUMBER);
        
        for (int i = 1; i <= MAX_NUMBER; i++) {
            final int number = i;
            executor.submit(() -> {
                try {
                    long steps = calculateCollatzSteps(number);
                    totalSteps.addAndGet(steps);
                } finally {
                    latch.countDown();
                }
            });
        }
        
        latch.await();
        
        executor.shutdown();
        executor.awaitTermination(1, TimeUnit.MINUTES);
        
        long endTime = System.currentTimeMillis();
        long totalTime = endTime - startTime;
        
        double averageSteps = (double) totalSteps.get() / MAX_NUMBER;
        
        System.out.println();
        System.out.println("=== Results ===");
        System.out.println("Total numbers processed: " + MAX_NUMBER);
        System.out.println("Total steps: " + totalSteps.get());
        System.out.println("Average steps per number: " + String.format("%.2f", averageSteps));
        System.out.println("Total execution time: " + totalTime + " ms (" + String.format("%.2f", totalTime / 1000.0) + " seconds)");
        System.out.println("Threads used: " + threadCount);
    }
}
