import random
import argparse


def generate_ranges(n, max_id=600_000_000_000_000):
    """Generate n ranges in format: start-end"""
    ranges = []
    for _ in range(n):
        start = random.randint(1, max_id - 1000)
        end = random.randint(start, start + random.randint(1, 50_000_000_000_000))
        ranges.append(f"{start}-{end}")
    return ranges


def generate_ids(m, max_id=600_000_000_000_000):
    """Generate m random IDs"""
    ids = [str(random.randint(1, max_id)) for _ in range(m)]
    return ids


def main():
    parser = argparse.ArgumentParser(
        description="Generate ranges and IDs in the specified format"
    )
    parser.add_argument(
        "-n",
        "--num-ranges",
        type=int,
        default=200,
        help="Number of ranges to generate (default: 200)",
    )
    parser.add_argument(
        "-m",
        "--num-ids",
        type=int,
        default=1000,
        help="Number of IDs to generate (default: 1000)",
    )
    parser.add_argument(
        "--max-id",
        type=int,
        default=600_000_000_000_000,
        help="Maximum ID value (default: 600 trillion)",
    )
    parser.add_argument(
        "-o",
        "--output",
        type=str,
        help="Output file (if not specified, prints to stdout)",
    )

    args = parser.parse_args()

    # Generate ranges and IDs
    ranges = generate_ranges(args.num_ranges, args.max_id)
    ids = generate_ids(args.num_ids, args.max_id)

    # Combine output
    output_lines = ranges + [""] + ids
    output = "\n".join(output_lines)

    # Write to file or print
    if args.output:
        with open(args.output, "w") as f:
            f.write(output)
        print(
            f"Generated {args.num_ranges} ranges and {args.num_ids} IDs to {args.output}"
        )
    else:
        print(output)


if __name__ == "__main__":
    main()
