"""Import accepted C++ submissions via the signed Codeforces API."""

import base64
from dataclasses import dataclass
import hashlib
import json
import re
import secrets
import time
from urllib.error import HTTPError, URLError
from urllib.parse import quote, urlencode
from urllib.request import Request, urlopen

BASE = "https://codeforces.com"
CHUNK_SIZE = 200


class CodeforcesError(RuntimeError):
    pass


@dataclass(frozen=True)
class Problem:
    contest: int
    index: str
    title: str
    rating: int | None
    tags: tuple[str, ...]
    submission: int
    submitted_in: int

    @property
    def id(self):
        return f"{self.contest}{self.index}"

    @property
    def contest_url(self):
        section = "gym" if self.contest >= 100000 else "contest"
        return f"{BASE}/{section}/{self.contest}"

    @property
    def url(self):
        return f"{self.contest_url}/problem/{self.index}"

    @property
    def submission_url(self):
        section = "gym" if self.submitted_in >= 100000 else "contest"
        return f"{BASE}/{section}/{self.submitted_in}/submission/{self.submission}"


def signed_url(handle, key, secret, offset):
    method = "user.status"
    params = {
        "handle": handle, "apiKey": key, "time": str(int(time.time())),
        "from": str(offset), "count": str(CHUNK_SIZE), "includeSources": "true", "lang": "en",
    }
    query = urlencode(sorted(params.items()), quote_via=quote)
    nonce = secrets.token_hex(3)
    signature = hashlib.sha512(f"{nonce}/{method}?{query}#{secret}".encode()).hexdigest()
    return f"{BASE}/api/{method}?{query}&apiSig={nonce}{signature}"


def submission_page(handle, key, secret, offset):
    for attempt in range(3):
        if attempt:
            time.sleep(2.2 * attempt)
        request = Request(signed_url(handle, key, secret, offset),
                          headers={"Accept": "application/json", "User-Agent": "Codeforces-Solutions/1.0"})
        try:
            with urlopen(request, timeout=35) as response:
                payload = json.load(response)
        except HTTPError as error:
            if error.code in {429, 502, 503, 504} and attempt < 2:
                continue
            raise CodeforcesError(f"Codeforces returned HTTP {error.code}.") from None
        except (URLError, TimeoutError):
            if attempt < 2:
                continue
            raise CodeforcesError("Could not reach the Codeforces API.") from None
        except ValueError:
            raise CodeforcesError("Codeforces returned a response that was not JSON.") from None

        if isinstance(payload, dict) and payload.get("status") == "OK" and isinstance(payload.get("result"), list):
            return payload["result"]
        comment = str(payload.get("comment", "")).lower() if isinstance(payload, dict) else ""
        if "call limit" in comment and attempt < 2:
            continue
        if "handle" in comment:
            raise CodeforcesError("Codeforces rejected the handle. Use the handle that owns the API key.")
        if any(fragment in comment for fragment in ("key", "signature", "authorized", "permission", "source")):
            raise CodeforcesError("Codeforces rejected source access. Check the API key, secret, and account handle.")
        raise CodeforcesError("Codeforces rejected the submission request.")


def accepted_submissions(handle, key, secret):
    offset = 1
    while True:
        page = submission_page(handle, key, secret, offset)
        for submission in page:
            if submission.get("verdict") != "OK" or "C++" not in submission.get("programmingLanguage", ""):
                continue
            problem = submission["problem"]
            contest = problem.get("contestId") or submission.get("contestId")
            index = problem["index"]
            if not isinstance(contest, int) or contest < 1 or not re.fullmatch(r"[A-Za-z][A-Za-z0-9]{0,15}", index):
                continue
            yield Problem(
                contest, index, problem["name"], problem.get("rating"),
                tuple(problem.get("tags", [])), submission["id"], submission.get("contestId") or contest,
            ), source_code(submission)
        if len(page) < CHUNK_SIZE:
            return
        offset += len(page)
        time.sleep(2.1)


def source_code(submission):
    for field in ("source", "sourceCode"):
        code = submission.get(field)
        if isinstance(code, str) and code.strip():
            return code
    encoded = submission.get("sourceBase64")
    if isinstance(encoded, str) and encoded:
        try:
            return base64.b64decode(encoded + "=" * (-len(encoded) % 4), altchars=b"-_", validate=True).decode()
        except (ValueError, UnicodeError):
            return None
    return None


def contest_names(gym=False):
    query = urlencode({"gym": str(gym).lower(), "lang": "en"})
    request = Request(f"{BASE}/api/contest.list?{query}",
                      headers={"Accept": "application/json", "User-Agent": "Codeforces-Solutions/1.0"})
    try:
        with urlopen(request, timeout=20) as response:
            payload = json.load(response)
        if payload["status"] == "OK":
            return {entry["id"]: entry["name"] for entry in payload["result"]}
    except (URLError, TimeoutError, ValueError, KeyError, TypeError):
        pass
    raise CodeforcesError("Could not fetch the public Codeforces contest list.")
