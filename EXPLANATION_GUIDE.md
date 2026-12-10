# Explanation Writing Guide

Adapted from the AiaSoft Solutions writing guide for English Codeforces write-ups. The sync script sends this file to Gemini when it drafts an explanation.

## Voice

- Write conversational, precise English for a reader who already knows C++. Use direct language and vary sentence length.
- Name the actual invariant, data structure, or quantity being tracked. For example, “We keep a running XOR so repeated values cancel” tells the reader more than “We loop through the array.”
- Go straight to the non-obvious part. Skip boilerplate introductions, mechanical transitions, and explanations of basic syntax.
- Ground the write-up in the accepted code and available statement. Use “we” naturally. Describe alternative approaches as possibilities and keep the author’s personal thought process out of the draft.
- When the statement is unavailable, explain what the implementation shows. State important assumptions explicitly.

## Sections

### Technique

Name the specific technique used by this implementation in a short phrase. For example, “Prefix sums with binary search” is more useful than “Arrays.” Use the accepted code to decide. Name a single technique when the code implements one. If it recurses into neighbors, call it DFS and describe how the recursion is used.

### Approach

Explain the strategy in about three to eight sentences. Start with the key observation, then describe how the implementation uses it. Name the state or data the algorithm maintains and what it returns. Trace the relevant loops, helper calls, state updates, and final calculation before writing. Use those observations to check that the approach and technique describe the same implementation.

### Why it works

Give the reasoning that connects the algorithm to the result. An invariant, an exchange argument, or an explanation of why the cases cover all possibilities can work. Match the reasoning to this solution.

### Complexity

Give time complexity and auxiliary space complexity. Define variables such as the number of vertices, edges, and test cases. Derive a worst-case bound from all phases of the submitted program. Check how often each helper runs and how much work one call can do. Include nested scans, repeated traversals, container operations, resets, and recursion space when relevant. Report the cost of this implementation even if the problem has a faster solution.

### Key insights

Include up to three short observations that would help someone solve the problem. Make each observation specific to the problem and avoid repeating the approach.

### Common mistakes

Optional. Include up to three plausible traps that follow from the source or statement, such as an overflow risk supported by the constraints. Explain what would go wrong.

### Walkthrough

Optional. When an official sample is available and a trace helps, walk through the relevant updates and show how they lead to the sample result. Use the statement’s input and output. Leave this section empty if a sample is unavailable.
