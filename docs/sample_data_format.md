# Atlas CSV Tick Data Format

Atlas expects one tick per CSV line.

## Columns

1. `timestamp` - ISO 8601 timestamp in UTC or an exchange-local timestamp with timezone clearly documented
2. `symbol` - Instrument identifier, such as `AAPL` or `ESZ6`
3. `side` - `B` for bid or `A` for ask
4. `price` - Decimal price for the level or tick
5. `size` - Quantity available at that price
6. `event_type` - Optional field for future use, such as `trade`, `quote`, or `snapshot`

## Example

```csv
2026-08-19T09:30:00.123Z,AAPL,B,225.14,100,quote
2026-08-19T09:30:00.124Z,AAPL,A,225.16,200,quote
2026-08-19T09:30:00.125Z,AAPL,B,225.13,150,trade
```

## Notes

- The first line may be a header, but the current `main.cpp` just prints every line it reads.
- If you add order book logic later, you can extend this format with sequence numbers, exchange IDs, or order IDs.
