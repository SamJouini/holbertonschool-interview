#!/usr/bin/python3
"""Recursively counts keywords in the titles of a subreddit's hot posts."""
import requests


def count_words(subreddit, word_list, after=None, counts=None):
    """Queries the Reddit API recursively and prints sorted keyword counts.

    Args:
        subreddit: name of the subreddit to query
        word_list: list of keywords to count (case-insensitive)
        after: pagination token for the next page (internal use)
        counts: dict of running totals (internal use)
    """
    if counts is None:
        counts = {}
        for word in word_list:
            word = word.lower()
            counts[word] = counts.get(word, 0)
        # duplicates in word_list are summed by tracking multiplicity
        multiplicity = {}
        for word in word_list:
            word = word.lower()
            multiplicity[word] = multiplicity.get(word, 0) + 1
        counts = {w: [0, m] for w, m in multiplicity.items()}

    url = "https://www.reddit.com/r/{}/hot.json".format(subreddit)
    headers = {"User-Agent": "linux:count_words:v1.0 (by /u/student)"}
    params = {"limit": 100}
    if after:
        params["after"] = after

    try:
        response = requests.get(url, headers=headers, params=params,
                                allow_redirects=False, timeout=10)
        if response.status_code != 200:
            return
        data = response.json().get("data", {})
    except (requests.RequestException, ValueError):
        return

    for child in data.get("children", []):
        title = child.get("data", {}).get("title", "")
        for token in title.lower().split():
            if token in counts:
                counts[token][0] += 1

    next_after = data.get("after")
    if next_after:
        return count_words(subreddit, word_list, next_after, counts)

    results = {w: c * m for w, (c, m) in counts.items() if c * m > 0}
    for word, total in sorted(results.items(), key=lambda kv: (-kv[1], kv[0])):
        print("{}: {}".format(word, total))
