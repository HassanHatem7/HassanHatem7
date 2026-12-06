# Publishing this profile repository

This repository must be named exactly after the verified GitHub username to display its README on the profile. Confirm the signed-in username in GitHub before adding a remote.

If the profile repository already exists and has an `origin` remote:

```bash
git add -A
git commit -m "Organize engineering portfolio"
git push -u origin main
```

If the special profile repository does not exist and GitHub CLI is authenticated, replace `<username>` with the verified username:

```bash
gh repo create <username> --public --source . --remote origin --push
```

The public copy excludes raw TÜBİTAK identity pages and Wi-Fi credentials. Review the project role notes and attribution questions before treating every folder as a final personal-authorship claim.
