# Assignment 2 - Trigonometry

The program is written in C++ using raylib. The purpose of this assignment is to demonstrate how sine and cosine work and how they can be used to draw, move and rotate objects in games.

## Controls

- 1-6: Switch between tasks.
- Up and Down: Change the amplitude in Task 3 or the radius in Tasks 4-6.
- Left and Right: Change the phase in Task 3.
- Escape: Close the program.

## Task 1 - Sine and cosine forming a circle

To understand how sine and cosine form a circle, we can start by looking at a right-angled triangle.

A right-angled triangle has three sides. The longest side is called the hypotenuse. The relationship between the three sides can be described using the Pythagorean theorem.

```text
a² + b² = c²
```

If we place the triangle inside a circle, with one corner at the center of the circle, the hypotenuse becomes the radius of the circle.

We can use cosine to calculate the horizontal distance and sine to calculate the vertical distance.

```text
a = r * cos(theta)
b = r * sin(theta)
c = r
```

- `r` is the radius of the circle.
- `theta` is the angle.
- `a` is the horizontal distance.
- `b` is the vertical distance.
- `c` is the distance from the center to the point.

Sine and cosine have a mathematical relationship similar to the Pythagorean theorem.

```text
cos²(theta) + sin²(theta) = 1
```

This describes a circle with a radius of 1, also known as a unit circle.

If we want a larger circle, we multiply sine and cosine by the desired radius.

```text
(r * cos(theta))² + (r * sin(theta))² = r²
```

This can also be written as:

```text
r² * (cos²(theta) + sin²(theta)) = r²
```

Since sine squared plus cosine squared always equals 1, we get:

```text
r² * 1 = r²
```

This proves that the distance from the center to the point remains the same regardless of the angle. If the angle continuously changes, the point travels around the center in a circle.

### Implementation

To draw the point on the screen, I use the following calculations:

```cpp
x = c_x + r * cos(theta);
y = c_y - r * sin(theta);
```

- `c_x` is the X coordinate of the center of the circle.
- `c_y` is the Y coordinate of the center of the circle.
- `r` is the radius.
- `theta` is the angle in radians.

I add the center coordinates because I want the circle to be positioned in the middle of the screen instead of at the origin.

I subtract the sine value because the Y axis in raylib increases downwards instead of upwards.

To make the point continuously rotate, I increase the angle every frame.

```cpp
theta += 0.01f;
```

The larger the value I add to the angle, the faster the point rotates.

**Use in games:** Making objects orbit other objects, calculating projectile directions or determining which direction a character is facing.

## Task 2 - Sine wave

In Task 1, sine was used to calculate the vertical position of a point moving around a circle.

If we look only at the vertical position of that point as it rotates, we can see that it repeatedly moves up and down.

Sine always returns a value between -1 and 1.

Some examples of sine at different angles are:

```text
sin(0 degrees)   =  0
sin(90 degrees)  =  1
sin(180 degrees) =  0
sin(270 degrees) = -1
sin(360 degrees) =  0
```

If we plot these values next to each other along the X axis, they create a wave-like pattern.

### Implementation

Instead of calculating both the X and Y coordinates using sine and cosine, I go through every X coordinate on the screen and use sine to calculate the corresponding Y coordinate.

```cpp
y = A * sin(0.01 * x + theta) + GetScreenHeight() / 2;
```

Since sine only returns values between -1 and 1, the wave would be very small if I used these values directly as pixel coordinates.

To make the wave larger, I multiply sine by an amplitude of 150.

```text
150 * sin(theta)
```

The result can now be anywhere between -150 and 150.

I multiply the X coordinate by 0.01 to control how quickly the angle changes as I move across the screen.

```text
0.01 * x
```

A smaller value spreads the wave out, while a larger value makes the wave more compressed.

I then add half of the screen height to move the middle of the wave to the center of the screen.

```cpp
GetScreenHeight() / 2
```

Finally, I increase `theta` every frame to make the wave move horizontally.

**Use in games:** Making objects float up and down, creating water waves or making flying enemies move in a wave pattern.

## Task 3 - Amplitude and phase shift

In Task 2, the wave had a fixed amplitude. In this task, I allow the player to change both the amplitude and the phase of the wave.

### Amplitude

Amplitude describes the distance between the middle of the wave and its highest or lowest point.

Since sine returns values between -1 and 1, we can change the amplitude by multiplying sine by a number.

For example:

```text
1 * sin(theta)
```

The result is between -1 and 1.

```text
150 * sin(theta)
```

The result is between -150 and 150.

```text
300 * sin(theta)
```

The result is between -300 and 300.

Doubling the amplitude doubles the height of the wave without changing the horizontal distance between its peaks.

I use the Up and Down arrow keys to change the amplitude.

### Phase shift

A phase shift changes where a wave starts.

We already know that sine returns different values depending on the angle.

```text
sin(0 degrees)  = 0
sin(90 degrees) = 1
```

If we add 90 degrees to the angle before calculating sine, the result changes.

```text
sin(0 degrees + 90 degrees) = 1
```

Instead of starting at 0, the wave now starts at 1.

If we do this for every point along the wave, the entire wave moves horizontally.

```text
sin(theta)
sin(theta + c)
```

The variable `c` represents the phase shift.

Adding a constant inside the sine function moves the wave horizontally, while adding a constant outside the sine function moves it vertically.

```text
sin(theta + c)    Horizontal movement
sin(theta) + c    Vertical movement
```

I use the Left and Right arrow keys to change the phase.

### Implementation

The complete calculation is:

```cpp
y = A * sin(0.01 * x + theta + c) + GetScreenHeight() / 2;
```

- `A` controls the amplitude.
- `c` controls the phase shift.
- `x` is the current horizontal position.
- `theta` changes every frame.
- Half of the screen height places the wave in the middle of the screen.

I also draw a gray reference wave with a fixed amplitude of 150 and no additional phase shift. This makes it easier to see how changing the amplitude and phase affects the green wave.

**Use in games:** Changing how far moving platforms travel or making multiple enemies follow the same movement pattern at different times.

## Task 4 - Rotating point

In Task 1, I proved that sine and cosine can be used to make a point travel around a circle.

I can now reuse the same calculations to create a rotating point with a configurable distance from the center.

```cpp
x = c_x + r * cos(theta);
y = c_y - r * sin(theta);
```

The radius determines how far away the point is from the center.

For example, if the radius is 100, the point will always be 100 pixels away from the center.

If I increase the radius to 200, the point will always be 200 pixels away from the center.

The size of the circle changes, but the circular movement remains the same.

I use the Up and Down arrow keys to change the radius.

To keep the point rotating, I continuously increase the angle.

```cpp
theta += 0.01f;
```

A full rotation is 360 degrees, which is the same as 2 * PI radians.

```text
90 degrees  = 0.5 * PI
180 degrees = PI
270 degrees = 1.5 * PI
360 degrees = 2 * PI
```

Sine and cosine repeat their values after every full rotation, which allows the point to rotate continuously.

**Use in games:** Making weapons orbit the player, making planets orbit stars or creating rotating obstacles.

## Task 5 - Rotating square

In Task 4, I used sine and cosine to rotate a single point around the center of the screen.

A square has four corners. Instead of rotating one point, I can rotate four points around the same center.

A full circle is 360 degrees. If I divide the circle into four equal parts, I get:

```text
360 / 4 = 90 degrees
```

This means that I can create four evenly spaced points around a circle by placing them 90 degrees apart.

Since the sine and cosine functions in C++ use radians, I use PI instead of degrees.

```text
Point 1: theta
Point 2: theta + 0.5 * PI
Point 3: theta + PI
Point 4: theta + 1.5 * PI
```

All four points have the same distance from the center, but different angles.

If I connect these four points using lines, they form a square.

### Implementation

The position of the first point is calculated in the same way as in Task 4.

```cpp
x_1 = c_x + r * cos(theta);
y_1 = c_y - r * sin(theta);
```

To calculate the second point, I add 90 degrees to the angle.

```cpp
x_2 = c_x + r * cos(theta + 0.5f * PI);
y_2 = c_y - r * sin(theta + 0.5f * PI);
```

I repeat this for the remaining two points, using their respective angles.

I then connect the points using `DrawLine()`.

```text
Point 1 -> Point 2
Point 2 -> Point 3
Point 3 -> Point 4
Point 4 -> Point 1
```

When I increase `theta`, all four points move around the center at the same time.

Since the distance between their angles is always 90 degrees and they all have the same radius, the square keeps its shape while rotating.

### Changing the size

The radius is the distance from the center of the square to one of its corners.

If I increase the radius, all four corners move further away from the center, making the square larger.

If I decrease the radius, all four corners move closer to the center, making the square smaller.

I use the Up and Down arrow keys to change the radius.

**Use in games:** Rotating objects, obstacles, weapons or collision shapes.

## Task 6 - Moving and rotating square

In Task 5, I created a rotating square whose center remains in the middle of the screen.

In Task 2, I showed that sine can be used to create repeating movement between two values.

By combining these two concepts, I can make the square move back and forth while it is rotating.

### Horizontal movement

Sine repeatedly changes between -1 and 1.

```text
0 -> 1 -> 0 -> -1 -> 0
```

If I multiply sine by 200, the result repeatedly changes between -200 and 200.

```text
200 * sin(theta)
```

This can be used to represent horizontal movement.

When the result is negative, the square moves to the left of the center.

When the result is positive, the square moves to the right of the center.

When the result is 0, the square is in the middle.

### Implementation

Instead of keeping the X coordinate of the center constant, I calculate it using sine.

```cpp
c_x = (GetScreenWidth() / 2 - r - 10) * sin(theta) + (GetScreenWidth() / 2);
```

Half of the screen width gives me the horizontal center of the screen.

```cpp
GetScreenWidth() / 2
```

I also need to prevent the square from moving outside the screen.

Since the corners are a distance of `r` from the center, I subtract the radius from the available movement distance. I also subtract another 10 pixels to leave a small gap between the square and the edge of the screen.

```cpp
GetScreenWidth() / 2 - r - 10
```

For example, if the screen width is 1280 pixels and the radius is 150 pixels, the available movement distance is:

```text
1280 / 2 - 150 - 10 = 480
```

The center of the square can therefore move 480 pixels to the left or right of the center of the screen.

I keep the Y coordinate constant because the square should only move horizontally.

```cpp
c_y = GetScreenHeight() / 2;
```

The four corners are still calculated in the same way as in Task 5, but they now use the moving center of the square.

When I increase `theta`, two things happen:

- The center of the square moves horizontally according to sine.
- The four corners rotate around the center according to sine and cosine.

This results in a square that continuously moves back and forth while rotating.

**Use in games:** Creating moving traps, rotating platforms, moving obstacles or enemies with repeating movement patterns.