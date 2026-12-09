import csv
import random
import time


ROW_COUNT = 1_000_000
OUTPUT_FILE = "sample_trades.csv"
START_PRICE = 50_000.0


def generate_sample_data():
    price = START_PRICE
    timestamp_ms = int(time.time() * 1000)

    with open(OUTPUT_FILE, "w", newline="", encoding="ascii") as output:
        writer = csv.writer(output, lineterminator="\n")
        writer.writerow(("timestamp_ms", "price", "quantity", "is_buy"))

        for row_number in range(1, ROW_COUNT + 1):
            timestamp_ms += random.randint(1, 10)
            price += 0.002 + random.gauss(0.0, 2.5)
            price = max(0.01, price)
            quantity = random.uniform(0.001, 2.0)
            is_buy = random.randint(0, 1)

            writer.writerow((
                timestamp_ms,
                f"{price:.2f}",
                f"{quantity:.6f}",
                is_buy,
            ))

            if row_number % 250_000 == 0:
                print(f"Generated {row_number:,} rows")


if __name__ == "__main__":
    generate_sample_data()
    print(f"Wrote {ROW_COUNT:,} rows to {OUTPUT_FILE}")
