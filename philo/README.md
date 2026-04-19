*This project has been created as part of the 42 curriculum by made-jes.*

# Philosophers

## Description

The Philosophers project is a classic concurrency problem based on the Dining Philosophers scenario.

A number of philosophers sit around a circular table with a bowl of spaghetti in the center. Each philosopher has one fork, but must use two forks to eat. Their routine consists of three actions:

- 🍝 Eating
- 🧠 Thinking
- 😴 Sleeping

A philosopher cannot perform more than one action at the same time. For example, while eating, they are neither thinking nor sleeping.

In this simulation:

- Philosophers are represented as threads
- Forks are shared resources

The project focuses on:

- Multithreading in C
- Synchronization (mutexes, locks)
- Avoiding race conditions
- Preventing deadlocks
- Writing efficient and safe concurrent code

💡 Intuition

A simple real-world analogy is your phone:

- A music app and a notification system both use the audio resource
- When a notification arrives, the music volume lowers temporarily
- After the notification plays, the music resumes normally

This demonstrates how multiple processes share and coordinate access to the same resource.

## Instructions

```bash
# Clone the repository
git clone [your-repository-url]
cd philo/philo

# Compile the project
make

# Run philo
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

### Arguments

- number_of_philosophers: total number of philosophers (and forks)
- time_to_die: time (ms) before a philosopher dies if they don’t eat
- time_to_eat: time (ms) spent eating
- time_to_sleep: time (ms) spent sleeping
- number_of_times_each_philosopher_must_eat (optional): simulation stops once all philosophers have eaten this many times

### Checking memory and threads

To check for data races, you can use Helgrind (Valgrind tool):

```bash
valgrind --tool=helgrind ./philo [arguments]
```

# Resources

- 42 Guide
https://42-cursus.gitbook.io/guide/3-rank-03/philosophers

- Threads, mutexes, and race conditions (ELI5)
https://www.youtube.com/watch?v=mvZKu0DfFLQ

- Dining Philosophers
https://www.youtube.com/watch?v=zOpzGHwJ3MU

- Threads in Operating Systems
https://www.geeksforgeeks.org/operating-systems/thread-in-operating-system/

# Notes

- AI tools were used as a support resource to better understand threading behavior and debug edge cases (e.g., philosophers dying unexpectedly).
- A visualizer was also used to validate correctness and ensure proper fork handling and scheduling.

- Philo visualizer:
https://rom98759.github.io/Philosophers-visualizer/
