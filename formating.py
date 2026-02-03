import pandas as pd

INPUT_CSV = "atp_matches_2024.csv"
OUTPUT_H2H = "h2h_2024_pbase_simple.csv"

def build_h2h_service_table(df: pd.DataFrame) -> pd.DataFrame:
    # Winner kao server
    w = pd.DataFrame({
        "server": df["winner_name"],
        "opponent": df["loser_name"],
        "svpt": df["w_svpt"],
        "won": df["w_1stWon"] + df["w_2ndWon"],
    })

    # Loser kao server
    l = pd.DataFrame({
        "server": df["loser_name"],
        "opponent": df["winner_name"],
        "svpt": df["l_svpt"],
        "won": df["l_1stWon"] + df["l_2ndWon"],
    })

    long_df = pd.concat([w, l], ignore_index=True)
    long_df = long_df.dropna(subset=["server", "opponent", "svpt", "won"])
    long_df = long_df[long_df["svpt"] > 0]

    # alfabetni par (p1, p2)
    long_df["p1"] = long_df["server"].where(
        long_df["server"] < long_df["opponent"],
        long_df["opponent"]
    )
    long_df["p2"] = long_df["opponent"].where(
        long_df["server"] < long_df["opponent"],
        long_df["server"]
    )

    # agregacija po paru + serveru
    agg = (
        long_df
        .groupby(["p1", "p2", "server"], as_index=False)
        .agg(
            service_points_won=("won", "sum"),
            service_points_total=("svpt", "sum"),
        )
    )

    agg["p_base"] = agg["service_points_won"] / agg["service_points_total"]

    # razdvajanje na p1 i p2 redove
    p1_rows = (
        agg[agg["server"] == agg["p1"]]
        .rename(columns={"p_base": "p1_base"})
        [["p1", "p2", "p1_base"]]
    )

    p2_rows = (
        agg[agg["server"] == agg["p2"]]
        .rename(columns={"p_base": "p2_base"})
        [["p1", "p2", "p2_base"]]
    )

    # spajanje u jedan red po paru
    out = pd.merge(p1_rows, p2_rows, on=["p1", "p2"], how="inner")

    return out.sort_values(["p1", "p2"]).reset_index(drop=True)


def main():
    df = pd.read_csv(INPUT_CSV)
    h2h = build_h2h_service_table(df)
    h2h.to_csv(OUTPUT_H2H, index=False)

    print(f"✅ Snimljeno: {OUTPUT_H2H}")
    print(h2h.head(20))


if __name__ == "__main__":
    main()
