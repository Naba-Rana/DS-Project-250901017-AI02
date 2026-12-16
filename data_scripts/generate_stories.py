"""Generate synthetic Instagram-style story records for StoryLoop."""
import csv
import os
import random

SEED = 42                 # fixed seed so results can be repeated
N = 100_000               # total stories
USERS = 5_000             # number of different users
WINDOW_MIN = 72 * 60      # stories are spread over 72 hours (in minutes)

random.seed(SEED)
os.makedirs("data", exist_ok=True)

records = []
for story_id in range(1, N + 1):
    user_id = random.randint(1, USERS)
    post_time = random.randint(0, WINDOW_MIN - 1)
    views = random.randint(0, 5000)
    records.append([story_id, user_id, post_time, views, "A"])  # A = active

def write_csv(path, rows):
    with open(path, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["story_id", "user_id", "post_time", "views", "status"])
        w.writerows(rows)

# Random order file
random.shuffle(records)
write_csv("data/stories_random_100000.csv", records)

# Sorted by post time (stories arriving in time order)
sorted_records = sorted(records, key=lambda r: r[2])
write_csv("data/stories_sorted_100000.csv", sorted_records)

# Small sample that is allowed on GitHub
write_csv("data/sample_stories_1000.csv", records[:1000])

print("Done: 100000 random, 100000 sorted and 1000 sample records created.")