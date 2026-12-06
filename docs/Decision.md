# Decisions

Each decision records the question, the options considered, the outcome, and its status.
Status values: Decided (agreed by both partners), As implemented (the code does this, not yet agreed), Open (needs a decision).

Partners: Person A (engine), Person B (game and GUI). Replace the placeholders before submission.

## D1. Language and toolchain
- Question: Which language and SFML version?
- Options: C++17 with SFML 2.6.1 (specification), or C++17 with SFML 2.6.2.
- Outcome: C++17 is decided. The development machine uses SFML 2.6.2 with MSVC. The specification requires SFML 2.6.1 with plain g++.
- Status: Decided. any sfml 2.6.x is valid

## D2. Heat penalty for negative edges (Bellman–Ford)
- Question: What heat does a negative edge add, given that algorithmic weights must not change?
- Options: absolute value of the weight; zero; a fixed penalty.
- Outcome (as implemented): the absolute value of the weight is added to route heat, for each edge on the final route.
- Status: Decided. The implementation adds the cost of edges on the final route. 

## D3. Which edges count toward route heat
- Question: Does heat count edges traversed on the final route, or every edge relaxed during the search?
- Outcome (as implemented): the final route only. Dijkstra and Bellman–Ford add the weight of each edge on the route returned by `pathEdgesTo`.
- Status: Decided final route only


## D4. Stars for non-route levels and hints
- Question: How are stars awarded for choice and identification missions, and does a hint cap them?
- Outcome (as implemented):
  - Choice missions (1.2, 3.x, 4.x): 3 stars with no mistakes, 2 with one mistake, 1 with two or more mistakes and a correct finish.
  - Identification missions (5.1, 5.2): if the player used Step or Run, the result is capped at 1 star.
  - A hint caps any result at 2 stars.
  - A failed run gets 0 stars.
- Status: As implemented. The Step/Run cap for 5.x was added beyond the specification, so the team must agree it.


## D5. Stars when Run completes a choice mission
- Question: Does Run (which completes the algorithm) earn full stars in choice missions?
- Outcome (as implemented): yes. Run on 1.2, 3.1, 3.2 or 4.1 with no mistakes gives 3 stars. Only identification missions are capped.
- Status: Decided it earns full stars


## D6. Mistake penalty and budget
- Question: How much heat does one wrong choice add, and how many mistakes end a level?
- Outcome (as implemented): each wrong choice adds the level's `mistakePenalty` (1 in every campaign level) to heat and one to the mistake count. The budget is `mistakeBudget` from the level file, default 7.
- Status: Decided for the current levels. The earlier "expand heat" item is covered by the default budget of 7. Confirm the value of 7 with both partners.


## D7. Disconnected graphs and spanning trees
- Question: What does MST return for a disconnected graph?
- Outcome: a minimum spanning forest, one tree per component, from both Kruskal and Prim. `isForest` reports it, and `Validator::checkMst` accepts it only with the forest flag set.
- Status: Decided. Matches the specification's proposed rule.


## D8. Bellman–Ford negative cycle in the campaign
- Question: Should a campaign level contain a reachable negative cycle?
- Outcome (as implemented): no. The negative-cycle branch is covered by unit tests in `test_bellman_ford.cpp` only.
- Status:  record that the unit test is the evidence.


## D9. Save files
- Question: Does campaign progress persist between sessions?
- Outcome (as implemented): no. Completion is kept in memory for one session.
- Status: Decided. The specification does not require a save file. Record this in the report's limitations.


## D10. Hint availability in the interface
- Question: Is there a hint button or key?
- Options: add a Hint button to the level screen; remove hints from the rules.
- Outcome: a Hint button on the level screen sends the Hint action. The hint names the choices the algorithm will accept at the current step. Using a hint caps the result at 2 stars. Hints are not counted as mistakes.
- Status: Decided. Implementation requires the toolbar change and the hint message change listed in `hint_button_code_changes.md`.