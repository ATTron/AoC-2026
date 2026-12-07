build day:
  bear -- clang -std=c11 -Wall -Wextra -o day{{day}} day{{day}}.c common.c

run day input=("input-" + day + ".txt"): (build day)
  ./day{{day}} {{input}}

clean:
  rm -f day1 day2 compile_commands.json
