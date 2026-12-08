# ResourceWatch -- Test Cases

**Project:** ResourceWatch -- Linux System Resource Monitoring
Application\
**Technology:** C++17, Qt6, Linux `/proc` filesystem\
**Document status:** Test plan. Record actual results after executing
each test.

## How to use this document

1.  Run ResourceWatch in the supported Ubuntu/Linux environment.
2.  Execute each test using the steps below.
3.  Write what actually happened in **Actual Result**.
4.  Set **Status** to `PASS` only when the actual result matches the
    expected result; otherwise set it to `FAIL`.
5.  If a test cannot be performed, leave it as `NOT RUN` and explain
    why.
6.  Capture screenshots or output files as evidence and save them in
    `tests/screenshots/`.

Do not report planned tests as passed tests. Do not use process-control
tests on critical system processes.

------------------------------------------------------------------------

## TC-01: CPU Usage Monitoring

-   **Objective:** Verify that the application displays CPU utilization.
-   **Precondition:** ResourceWatch is running on Linux.
-   **Steps:**
    1.  Open the Dashboard.
    2.  Observe the CPU usage card and graph.
    3.  Wait for at least two monitoring refreshes.
-   **Expected Result:** CPU usage is displayed as a percentage and the
    graph/card refreshes without crashing.
-   **Actual Result:** To be recorded after execution.
-   **Status:**  RUN

-   **Objective:** Verify that the application displays RAM utilization.
-   **Precondition:** ResourceWatch is running on Linux.
-   **Steps:**
    1.  Open the Dashboard.
    2.  Observe the memory/RAM usage card.
    3.  Wait for at least two refreshes.
-   **Expected Result:** RAM usage is displayed and updates
    periodically.
-   **Actual Result:** To be recorded after execution.
-   **Status:**  RUN
-   **Evidence:** ![CPU Monitoring](screenshots/cpu.jpeg)

## TC-02: Memory Usage Monitoring

-   **Objective:** Verify that the application displays RAM utilization.
-   **Precondition:** ResourceWatch is running on Linux.
-   **Steps:**
    1.  Open the Dashboard.
    2.  Observe the memory/RAM usage card.
    3.  Wait for at least two refreshes.
-   **Expected Result:** RAM usage is displayed and updates
    periodically.
-   **Actual Result:** To be recorded after execution.
-   **Status:**  RUN
-   **Evidence:** ![Memory Monitoring](screenshots/memory.jpeg)
  
## TC-03: Disk Usage Monitoring

-   **Objective:** Verify that the application displays disk
    utilization.
-   **Precondition:** ResourceWatch is running on Linux.
-   **Steps:**
    1.  Open the Dashboard or System Resources page.
    2.  Observe the disk usage value.
    3.  Wait for a refresh.
-   **Expected Result:** Disk usage is displayed as a percentage and the
    application remains responsive.
-   **Actual Result:** To be recorded after execution.
-   **Status:**  RUN
-   **Evidence:** ![Disk Monitoring](screenshots/disk.jpeg)

## TC-04: Process List Display

-   **Objective:** Verify that running processes are listed.
-   **Precondition:** ResourceWatch is running on Linux.
-   **Steps:**
    1.  Open the Processes page.
    2.  Inspect the process table.
    3.  Compare a visible PID/name with a process shown by a Linux
        process-listing command, if available.
-   **Expected Result:** The table displays process information such as
    PID, name, state and memory where available.
-   **Actual Result:** To be recorded after execution.
-   **Status:**  RUN
-   **Evidence:** ![Process List Display](screenshots/Process%20List%20Display.jpeg)

## TC-05: Process Search -- Existing Name

-   **Objective:** Verify that search filters the process list.
-   **Precondition:** At least one visible process name is known.
-   **Steps:**
    1.  Open the Processes page.
    2.  Enter a visible process name or a distinctive part of it in the
        search field.
    3.  Observe the filtered table.
-   **Expected Result:** Matching process rows remain visible;
    non-matching rows are filtered out.
-   **Actual Result:** To be recorded after execution.
-   **Status:**  RUN
-   **Evidence:** ![Process Search Existing Name](screenshots/Process%20Search-Existing%20Name.jpeg)

## TC-06: Process Search -- No Match

-   **Objective:** Check the search behavior for a name that does not
    match a listed process.
-   **Precondition:** Processes page is open.
-   **Steps:**
    1.  Enter a highly unlikely search string, for example
        `no_such_process_98765`.
    2.  Observe the process table.
    3.  Clear the search field.
-   **Expected Result:** No unrelated process is shown while the query
    is active; clearing the field restores the list. The application
    should not crash.
-   **Actual Result:** To be recorded after execution.
-   **Status:**  RUN
-   **Evidence:** ![Process Search No Match](screenshots/Process%20Search-%20No%20match.jpeg)

## TC-07: Process List Refresh

-   **Objective:** Verify that the Refresh action reloads process
    information.
-   **Precondition:** Processes page is open.
-   **Steps:**
    1.  Note the current process list.
    2.  Click Refresh.
    3.  Observe whether the table is reloaded.
-   **Expected Result:** The process table refreshes and remains usable.
-   **Actual Result:** To be recorded after execution.
-   **Status:**  RUN
-   **Evidence:** ![Process List Refresh](screenshots/Process%20List%20Refresh.jpeg)

## TC-08: Stop and Continue a Safe Test Process

-   **Objective:** Verify Stop and Continue controls on a process owned
    by the tester.
-   **Precondition:** A harmless, user-owned test process is running. Do
    not select system, desktop, or critical processes.
-   **Steps:**
    1.  Start a harmless test process in a terminal, for example
        `sleep 300`.
    2.  Find its PID in ResourceWatch.
    3.  Use Stop on that PID.
    4.  Verify that the process is stopped using a suitable Linux
        process inspection command.
    5.  Use Continue on the same process.
    6.  Verify that it resumes.
    7.  End the test process normally from the terminal when finished.
-   **Expected Result:** The selected test process stops and resumes;
    ResourceWatch remains responsive.
-   **Actual Result:** To be recorded after execution.
-   **Status:**  RUN
-   **Evidence:** `tests/screenshots/TC-08-process-control.png`

## TC-09: Zombie Process Count Display

-   **Objective:** Verify that the application displays a zombie-process
    count.
-   **Precondition:** Processes page is open.
-   **Steps:**
    1.  Observe the zombie process counter.
    2.  If the system has no zombie processes, record the displayed zero
        value.
    3.  Do not create or force a zombie process solely for this test.
-   **Expected Result:** A zombie count is displayed and the application
    handles a zero count correctly.
-   **Actual Result:** To be recorded after execution.
-   **Status:**  RUN
-   **Evidence:** ![Zombie Process Count](screenshots/Zombie%20Process%20Count%20Display.jpeg)

## TC-10: Bottleneck Threshold Boundary

-   **Objective:** Check behavior at and around a configured resource
    threshold.
-   **Precondition:** Bottleneck Detection page/settings are available;
    record the configured threshold values.
-   **Steps:**
    1.  Open the bottleneck settings or detection page.
    2.  Record the CPU, RAM and disk thresholds.
    3.  If the application permits safe threshold configuration, set a
        test threshold to a value that can be observed without stressing
        the machine.
    4.  Observe behavior when the displayed value is below, equal to,
        and above the configured threshold, if those values can be
        reached safely.
    5.  Restore the normal threshold settings.
-   **Expected Result:** Detection follows the configured comparison
    rule. Record the observed behavior at the boundary; do not assume
    whether equality triggers an alert until verified.
-   **Actual Result:** To be recorded after execution.
-   **Status:**  RUN
-   **Evidence:** ![Bottleneck Threshold](screenshots/Bottleneck%20Treshold.jpeg)

## TC-11: Consecutive High-Usage Detection

-   **Objective:** Check whether bottleneck detection follows its
    consecutive-sample requirement.
-   **Precondition:** Detection threshold and required sample count are
    known from the application configuration.
-   **Steps:**
    1.  Record the configured threshold and sample count.
    2.  Observe detection during normal system activity.
    3.  If a safe, naturally occurring high-usage condition is
        available, observe whether an alert appears only after the
        configured number of consecutive qualifying samples.
    4.  Do not deliberately overload the computer.
-   **Expected Result:** The application applies its configured
    consecutive-sample rule. Record the actual observations.
-   **Actual Result:** To be recorded after execution.
-   **Status:** RUN
-   **Evidence:** 

## TC-12: CSV Resource Logging

-   **Objective:** Verify that resource samples are saved to the CSV
    log.
-   **Precondition:** The application can write to its configured data
    directory.
-   **Steps:**
    1.  Start CSV/resource logging in the application.
    2.  Wait for several monitoring intervals.
    3.  Stop logging.
    4.  Inspect `data/resource_history.csv`.
-   **Expected Result:** The CSV file contains a header and newly
    recorded time, CPU, RAM and disk values.
-   **Actual Result:** To be recorded after execution.
-   **Status:** RUN
-   **Evidence:** `data/resource_history.csv` and
    `tests/screenshots/TC-12-logging.png`

## TC-13: Performance Report Generation

-   **Objective:** Verify that a performance report can be generated
    from available log data.
-   **Precondition:** Resource logging has produced a non-empty
    `data/resource_history.csv`.
-   **Steps:**
    1.  Confirm that the CSV file exists and contains data.
    2.  Use the application's report-generation action.
    3.  Open `reports/performance_report.txt`.
-   **Expected Result:** A report file is generated and contains summary
    information based on the available log data.
-   **Actual Result:** To be recorded after execution.
-   **Status:** RUN
-   **Evidence:** ![Performance Report](screenshots/performance%20report.jpeg)

## TC-14: Snapshot Comparison

-   **Objective:** Verify that two resource snapshots can be compared.
-   **Precondition:** Snapshot Comparison feature is available.
-   **Steps:**
    1.  Capture the first snapshot.
    2.  Wait for a short period while monitoring continues.
    3.  Capture the second snapshot.
    4.  Run the comparison.
-   **Expected Result:** The application displays differences between
    the two snapshots and identifies the largest change if supported by
    the implementation.
-   **Actual Result:** To be recorded after execution.
-   **Status:** RUN
-   **Evidence:** ![Snapshot Comparison](screenshots/snapshot%20comparison.jpeg)

## TC-15: Application Refresh During Process Changes

-   **Objective:** Check that process monitoring remains stable when the
    process list changes.
-   **Precondition:** ResourceWatch and the Processes page are open.
-   **Steps:**
    1.  Observe the process list.
    2.  Start a harmless short-lived user process in a terminal, such as
        `sleep 5`.
    3.  Refresh the process list while the process is running, then
        refresh again after it exits.
    4.  Observe the application for errors or a crash.
-   **Expected Result:** The process list updates as processes appear
    and disappear; the application remains responsive.
-   **Actual Result:** To be recorded after execution.
-   **Status:**  RUN
-   **Evidence:** ![Application Resource](screenshots/application%20resource%20during.jpeg)

------------------------------------------------------------------------

## Test Summary

Fill this table only after executing the tests.

  -----------------------------------------------------------------------
  Metric                                                           Result
  ------------------------------ ----------------------------------------
  Total documented test cases                                          15

  Passed                                                   To be recorded

  Failed                                                   To be recorded

  Not Run                                                    15 initially

  Tests involving                              TC-06 (execute and record)
  invalid/unmatched input        

  Boundary/edge checks            TC-09, TC-10, TC-11, TC-15 (execute and
                                                                  record)

  Repeated                          Not covered by this test plan; do not
  concurrency/race-condition                              claim completed
  tests                          
  -----------------------------------------------------------------------

## Notes and Defect Log

For every failed test, record: - Test case ID - Steps to reproduce -
Expected result - Actual result - Screenshot/log evidence - Fix applied
(if any) - Retest result and date

## Environment Record

Complete this before submitting the test report:

-   Operating system/distribution:
-   OS version:
-   Compiler version:
-   Qt version:
-   Build command:
-   Test execution date:
-   Tester(s):
