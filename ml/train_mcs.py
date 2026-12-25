import json
import joblib
import pandas as pd
from sklearn.ensemble import RandomForestClassifier
from sklearn.model_selection import train_test_split
from sklearn.metrics import accuracy_score

DATA_PATH = "data/phy_sweep.jsonl"
MODEL_PATH = "ml/mcs_model.joblib"
TARGET_BLER = 0.10  # Standard 3GPP 10% BLER threshold

def load_data(path: str) -> pd.DataFrame:
    with open(path, "r") as f:
        records = [json.loads(line) for line in f]
    return pd.DataFrame(records)

def build_training_labels(df: pd.DataFrame) -> pd.DataFrame:
    """
    For each SNR value, pick the modulation with the highest spectral_eff
    that still satisfies residual_bler <= TARGET_BLER.
    If neither satisfies it, default to QPSK (safest).
    """
    rows = []
    # TODO 14: Group `df` by "snr_db".
    # For each snr, filter rows where residual_bler <= TARGET_BLER.
    # If any exist, pick the row with the max `spectral_eff` and take its `modulation`.
    # Otherwise, pick "QPSK".
    # Append {"snr_db": snr, "best_mod": best_mod} to `rows`.
    return pd.DataFrame(rows)

def main():
    df = load_data(DATA_PATH)
    labeled_df = build_training_labels(df)

    # TODO 15: Split labeled_df into X = labeled_df[["snr_db"]] and y = labeled_df["best_mod"].
    # Use train_test_split, train a RandomForestClassifier, print accuracy_score,
    # and save the trained model with joblib.dump(model, MODEL_PATH).
    pass

if __name__ == "__main__":
    main()
