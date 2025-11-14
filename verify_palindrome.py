import sys

def is_palindrome(seq):
    return seq == seq[::-1]

def verify(input_file, student_file, expected_file):
    # --- Read input ---
    with open(input_file, "r") as f:
        n = int(f.readline().strip())
        nums = [int(f.readline().strip()) for _ in range(n)]

    # --- Read expected ---
    with open(expected_file, "r") as f:
        expected_lines = [line.strip() for line in f if line.strip()]
    expected_flag = int(expected_lines[0])

    # --- Read student output ---
    with open(student_file, "r") as f:
        student_lines = [line.strip() for line in f if line.strip()]
    if not student_lines:
        print("Student output empty")
        return False

    student_flag = int(student_lines[0])
    student_indices = []
    if student_flag == 1 and len(student_lines) > 1:
        student_indices = list(map(int, student_lines[1].split()))

    # --- Step 1: Compare existence flag ---
    if expected_flag != student_flag:
        print(f"Mismatch: Expected {expected_flag}, got {student_flag}")
        return False

    if expected_flag == 0:
        # Both say no palindrome exists
        print("Both agree no palindrome exists.")
        return True

    # --- Step 2: Validate student's indices ---
    if not student_indices:
        print("Student output says 1 but no indices provided.")
        return False

    if any(idx < 0 or idx >= n for idx in student_indices):
        print("Invalid index in student's output.")
        return False

    subseq = [nums[idx] for idx in student_indices]

    if len(subseq) < 5:
        print(f"Palindrome too short: {subseq}")
        return False

    if not is_palindrome(subseq):
        print(f"Indices do not form a palindrome: {subseq}")
        return False

    print("Student output is correct.")
    return True


if __name__ == "__main__":
    if len(sys.argv) != 4:
        print("Usage: python verify_palindrome.py <input_file> <student_file> <expected_file>")
        sys.exit(1)

    input_file, student_file, expected_file = sys.argv[1], sys.argv[2], sys.argv[3]
    ok = verify(input_file, student_file, expected_file)
    sys.exit(0 if ok else 1)
