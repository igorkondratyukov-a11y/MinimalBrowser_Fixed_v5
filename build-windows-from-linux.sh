#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"

need(){ command -v "$1" >/dev/null 2>&1 || { echo "ERROR: '$1' is required." >&2; exit 1; }; }
need git
need gh

gh auth status >/dev/null 2>&1 || { echo "ERROR: run 'gh auth login' once first." >&2; exit 1; }

if [[ ! -f .github/workflows/windows.yml ]]; then
  echo "ERROR: .github/workflows/windows.yml is missing." >&2
  exit 1
fi

if ! git rev-parse --is-inside-work-tree >/dev/null 2>&1; then
  echo "[1/6] Initializing Git repository..."
  git init -b main >/dev/null
fi

git config user.email >/dev/null 2>&1 || git config user.email "builder@minimalbrowser.local"
git config user.name >/dev/null 2>&1 || git config user.name "Minimal Browser Builder"
git branch -M main

git add .
if ! git diff --cached --quiet; then
  git commit -m "Build Minimal Browser for Windows" >/dev/null
fi

REMOTE="$(git remote get-url origin 2>/dev/null || true)"
if [[ -z "$REMOTE" ]]; then
  REPO_NAME="$(basename "$ROOT" | tr -cs 'A-Za-z0-9._-' '-')"
  REPO_NAME="${REPO_NAME%-}"
  [[ -n "$REPO_NAME" ]] || REPO_NAME="MinimalBrowser"
  echo "[2/6] Creating GitHub repository: $REPO_NAME"
  gh repo create "$REPO_NAME" --public --source=. --remote=origin --push
else
  echo "[2/6] Pushing to $REMOTE"
  git push -u origin main
fi

echo "[3/6] Starting Windows GitHub Actions build..."
gh workflow run windows.yml --ref main
sleep 3

RUN_ID="$(gh run list --workflow windows.yml --branch main --limit 1 --json databaseId -q '.[0].databaseId')"
[[ -n "$RUN_ID" ]] || { echo "ERROR: GitHub did not return a workflow run." >&2; exit 1; }

echo "[4/6] Waiting for Windows build (run $RUN_ID)..."
while :; do
  STATUS="$(gh run view "$RUN_ID" --json status -q .status)"
  CONCLUSION="$(gh run view "$RUN_ID" --json conclusion -q .conclusion)"
  printf '\r    status=%s conclusion=%s' "$STATUS" "${CONCLUSION:-pending}"
  [[ "$STATUS" == "completed" ]] && break
  sleep 10
done
echo

CONCLUSION="$(gh run view "$RUN_ID" --json conclusion -q .conclusion)"
if [[ "$CONCLUSION" != "success" ]]; then
  echo "ERROR: Windows build failed. Showing failed log:" >&2
  gh run view "$RUN_ID" --log-failed >&2 || true
  exit 1
fi

echo "[5/6] Downloading installer..."
rm -rf windows-artifact
mkdir -p windows-artifact
gh run download "$RUN_ID" -n MinimalBrowser-Windows-x64 -D windows-artifact
INSTALLER="$(find windows-artifact -type f -name 'MinimalBrowser-Setup.exe' -print -quit)"
[[ -n "$INSTALLER" ]] || { echo "ERROR: installer not found in artifact." >&2; find windows-artifact -type f -print >&2; exit 1; }
cp "$INSTALLER" "$ROOT/MinimalBrowser-Setup.exe"
rm -rf windows-artifact

echo "[6/6] DONE"
echo "Windows installer: $ROOT/MinimalBrowser-Setup.exe"
