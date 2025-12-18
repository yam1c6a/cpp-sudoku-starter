# Git & GitHub How To

📕 日本語版はこちら: [GitHowTo.md](GitHowTo.md)

A **very beginner-friendly Git guide** for learners using the C++ Sudoku Practice project.

This guide explains Git and GitHub in simple terms, focusing on **daily development workflow** rather than theory.

---

## What is Git?

Git is a tool that **records all changes** to your files.

GitHub is a place where you can **store those records online**.

```
Your PC
  ↓↑
 Git (history)
  ↓↑
GitHub (online storage)
```

---

## The Only 3 Commands You Need First

### 1. Save changes (commit)

```bash
git add .
git commit -m "message"
```

### 2. Upload to GitHub (push)

```bash
git push
```

### 3. Get latest changes (pull)

```bash
git pull
```

That’s enough to start developing.

---

## Common Git Commands

| What you want to do | Command |
|-------------------|---------|
| Check status | `git status` |
| Save changes | `git add .` → `git commit -m "msg"` |
| Upload changes | `git push` |
| Get updates | `git pull` |
| Create branch | `git checkout -b branch-name` |
| Switch branch | `git checkout branch-name` |
| Merge branch | `git merge branch-name` |
| View history | `git log` |

---

## What is a Branch?

A branch is like a **safe workspace**.

- `main` → stable version
- `gui-improve` → GUI work
- `cli-study` → CLI learning

Using branches prevents breaking the main code.

---

## Typical Workflow

```bash
git pull
git checkout -b today-work
# edit files
git add .
git commit -m "your work"
git push
```

When finished:

```bash
git checkout main
git merge today-work
git push
```

---

## When Errors Happen

### Push fails

Someone else updated the repo.

```bash
git pull
git push
```

### Merge conflict

Git found conflicting edits.

- Open the file
- Choose which code to keep
- Save and commit again

---

## What is .gitignore?

`.gitignore` tells Git **which files NOT to upload**.

Examples:

```
build/
.vs/
*.exe
*.obj
```

---

## Summary

Git workflow is simple:

1. Commit your changes
2. Push to GitHub
3. Pull updates
4. Use branches for safety

You can learn Git naturally while working on this project.
