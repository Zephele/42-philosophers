# 42-philosophers

![C](https://img.shields.io/badge/Language-C-blue)
![42](https://img.shields.io/badge/School-42_SP-black)
![Status](https://img.shields.io/badge/Status-Finished-brightgreen)

## 📌 About
Philosophers is a 42 project based on the classic **Dining Philosophers Problem**
by Edsger Dijkstra. The goal is to simulate philosophers sitting at a round table,
eating, thinking and sleeping — without any of them starving to death.
The challenge is to manage concurrent threads and avoid race conditions and deadlocks.

## 🍝 The Problem
- A number of philosophers sit at a round table with a bowl of spaghetti
- There is one fork between each pair of philosophers
- A philosopher needs **two forks** to eat
- After eating, they put the forks down and start sleeping
- After sleeping, they start thinking
- The simulation stops if any philosopher dies of starvation

## ⚙️ Arguments

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

| Argument | Description |
|---|---|
| `number_of_philosophers` | Number of philosophers (and forks) |
| `time_to_die` | Time in ms before a philosopher dies without eating |
| `time_to_eat` | Time in ms a philosopher takes to eat |
| `time_to_sleep` | Time in ms a philosopher takes to sleep |
| `[meals]` | Optional — simulation stops when all philosophers ate this many times |

## ▶️ Usage
Clone the repository and compile:
```bash
git clone https://github.com/Zephele/42-philosophers.git
cd 42-philosophers
make
```

Run the simulation:
```bash
./philo 5 800 200 200
./philo 5 800 200 200 7
```

## 🛠️ Technologies
- Language: C
- Concurrency: POSIX threads (`pthread`)
- Synchronization: Mutexes (`pthread_mutex_t`)

## 📚 What I learned
- Multithreading with `pthread_create` and `pthread_join`
- Mutex usage to prevent race conditions
- Deadlock detection and prevention strategies
- Precise time management with `gettimeofday` and `usleep`
- Concurrent programming and shared resource management

## Author
**Rafael Tanaka** — [GitHub](https://github.com/Zephele) · [LinkedIn](https://www.linkedin.com/in/rafael-tanaka-359232285/)
