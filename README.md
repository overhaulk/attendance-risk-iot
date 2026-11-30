# Fingerprint attendance and student risk modelling

An industrial IoT prototype connecting an ESP32 and GT5X fingerprint sensor to attendance reporting. The browser dashboard runs offline against two synthetic course exports. A separate PyTorch classifier uses attendance rates, absence streaks and marks to reproduce a demo risk label.

[Open the synthetic attendance dashboard](https://overhaulk.github.io/attendance-risk-iot/)

## Run the dashboard

From the repository root run `python -m http.server 8000 --bind 127.0.0.1` and open [the local dashboard](http://127.0.0.1:8000). The sample names, attendance and marks are generated. The professor view is a client-side demonstration control. A real deployment needs server-side authentication and access control.

## Run the model

```sh
python -m pip install -r requirements.txt
python train.py --attendance sample_attendance_iot.csv --demo-labels
python predict.py --attendance sample_attendance_iot.csv
```

The prediction script writes `ai_model/artifacts/risk_predictions.json` for the dashboard. Without that file the dashboard computes its display from attendance rules. The CSV labels provided for exercising `--labels` are also synthetic. Accuracy against either demo target measures agreement with a rule. Predicting academic outcomes would require independently collected outcomes, consent and a held-out cohort.

## Device setup

The enrollment and deletion sketches manage sensor templates. The attendance sketch maps a matched template ID to a configured demo name and sends the event to an operator-supplied endpoint. Copy `device_config.example.h` to `device_config.h` beside the attendance sketch and configure your own network and service before flashing. Open each sketch as a separate Arduino project. The local dashboard needs neither a sensor nor an online spreadsheet.

Codex assisted with sanitizing fixtures, repairing paths and documenting the integration. The hardware path was not revalidated in this revision.

The original team credited on the dashboard is Harsh Vardhan, Trisha Verma and Mehak Srivastava.
