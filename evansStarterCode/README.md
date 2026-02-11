Comments in order left on Canvas:

Additionally when copying over, lets remove most of the comments so the files are clean

Comments
The const overloads for operator[] do not follow the spec and add to technical debt.

In this situation, I would say it is acceptable to not repeat tests that are performing base-type arithmetic operations between vec2/ivec2 and vec3/ivec3, respectively. However, for the specialized behavior, additional tests are warranted.

Cohesion practices might, at the least, consider moving the Matrix class into its own header and source files. However, it might be worth considering separating the vec2 and vec3 implementations if they are not sharing a single template basis. To unify these into a library, a single header file could be created that #includes each of the separate headers.

The unit specializations should be refactored -- two initial thoughts. First, you used std::abs in the magnitude function, but chose to roll out ternary operators to do the same thing for the start of the unit methods -- a typo doing this 2 (ivec2) and 3 (ivec3) times could occur in which case it would have been safer to use the std::abs function again.

Second, direct use of an absolute value is not necessary within these function bodies. You already wrote a Manhattan distance in the specialization for integer magnitude, meaning you only need one line of code to test for returning a zero vector: if (magnitude() == 0) return ..;

