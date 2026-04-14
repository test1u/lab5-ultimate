import requests
import time

def test_time():
    for _ in range(5):
        try:
            r = requests.get("http://localhost:3030/time", timeout=5)
            if r.status_code == 200:
                data = r.json()
                assert "time" in data and data["time"] > 0
                print("Test /time: PASSED")
                return True
        except:
            time.sleep(2)
    return False

def test_metrics():
    requests.get("http://localhost:3030/time")
    r = requests.get("http://localhost:3030/metrics")
    assert r.json()["count"] >= 1
    print("Test /metrics: PASSED")

if __name__ == "__main__":
    if not test_time():
        exit(1)
    if not test_metrics():
	exit(1)
