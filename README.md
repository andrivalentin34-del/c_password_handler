# c_password_handler


C Password Checker & Hasher
A command-line tool written in C for evaluating password strength and generating secure hashes with Argon2.

Note: This project is a work in progress. 

What It Does
This utility provides a simple, interactive way to handle two fundamental password security tasks:

🔍 Strength Analysis: It evaluates a password against a set of common security criteria (length, character variety) and provides an immediate verdict on whether it's Weak, Medium, or Strong.

🔒 Secure Hashing: It generates a cryptographically secure hash of the password using the Argon2i algorithm. The output is a single string containing the salt, the hash, and all necessary parameters, ready to be stored safely in a database.

How It Works

The strength checker performs a basic analysis by scoring the password based on:

Length: More points are awarded for passwords longer than 8 and 12 characters.

Character Diversity: It checks for the presence of four distinct character types:

Uppercase letters (A-Z)

Lowercase letters (a-z)

Digits (0-9)

Special characters (!@#$%^&*, etc.)

The final score determines the password's rating.

Password Hashing with Argon2
For hashing, this tool uses libargon2, the reference implementation of the Argon2 algorithm.

Here’s the process:

Generate a Salt: A cryptographically secure random salt is created. This ensures that even identical passwords will have unique hashes, preventing rainbow table attacks.

Run Argon2 Algorithm: The password and salt are fed into the Argon2i function. Argon2 is intentionally resource-intensive (using specified amounts of memory and CPU time), which makes brute-force and GPU-based cracking attacks extremely slow and costly for an attacker.

Encode the Output: The final output is an encoded string in a standard format (e.g., $argon2i$v=19$m=65536,t=2,p=1$...). This string contains everything needed to verify the password later: the algorithm type, version, cost parameters, the salt, and the hash itself.
