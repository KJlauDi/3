import java.util.concurrent.*;
import java.util.concurrent.atomic.AtomicLong;
import java.util.concurrent.atomic.AtomicInteger;

public class CollatzWorkStealing {
    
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
    
    public static void main(String[] args) throws InterruptedException, ExecutionException {
        final int MAX_NUMBER = 10_000_000;
        
        System.out.println("=== Collatz Conjecture Calculator (Work-Stealing Pool) ===");
        System.out.println("Calculating for numbers 1 to " + MAX_NUMBER);
        System.out.println();
        
        int parallelism;
        if (args.length > 0) {
            parallelism = Integer.parseInt(args[0]);
            System.out.println("Using parallelism level: " + parallelism + " (manual)");
        } else {
            parallelism = Runtime.getRuntime().availableProcessors();
            System.out.println("Using parallelism level: " + parallelism + " (auto-detected)");
        }
        
        System.out.println();
        System.out.println("Starting calculations...");
        
        long startTime = System.currentTimeMillis();
        
        ForkJoinPool forkJoinPool = new ForkJoinPool(parallelism);
        
        AtomicLong totalSteps = new AtomicLong(0);
        AtomicInteger currentNumber = new AtomicInteger(1);
        
        Future<?>[] futures = new Future<?>[parallelism * 2];
        
        for (int i = 0; i < futures.length; i++) {
            futures[i] = forkJoinPool.submit(() -> {
                int number;
                while ((number = currentNumber.getAndIncrement()) <= MAX_NUMBER) {
                    long steps = calculateCollatzSteps(number);
                    totalSteps.addAndGet(steps);
                }
            });
        }
        
        for (Future<?> future : futures) {
            future.get();
        }
        
        forkJoinPool.shutdown();
        forkJoinPool.awaitTermination(1, TimeUnit.MINUTES);
        
        long endTime = System.currentTimeMillis();
        long totalTime = endTime - startTime;
        
        double averageSteps = (double) totalSteps.get() / MAX_NUMBER;
        
        System.out.println();
        System.out.println("=== Results ===");
        System.out.println("Total numbers processed: " + MAX_NUMBER);
        System.out.println("Total steps: " + totalSteps.get());
        System.out.println("Average steps per number: " + String.format("%.2f", averageSteps));
        System.out.println("Total execution time: " + totalTime + " ms (" + String.format("%.2f", totalTime / 1000.0) + " seconds)");
        System.out.println("Parallelism level: " + parallelism);
    }
}
