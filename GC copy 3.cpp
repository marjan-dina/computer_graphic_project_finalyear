#define GL_SILENCE_DEPRECATION
#include <OpenGL/gl.h>
#include <GLUT/glut.h>
#include <cstdlib>
#include<math.h>
float shift = 0;
double s=.07;
int i;
bool isDay = true;
float xpos = -1;
float animationTime = 0.0f;

// === SKY COLOR TRANSITION ===
float skyFactor = 1.0f;  
// 1.0 = full day, 0.0 = full night

float dayNightFactor = 1.0f;  // Transition factor for day/night
bool goingToNight = false;     // Flag for transitioning to night

const float SKY_STEP = 0.02f;
const float DAY_LIMIT = 35.0f;
const float TOP_LIMIT = 95.0f;

// === SUN/MOON VARIABLES ===
float sunMoonProgress = 0.0f;  // Progress along the arc (0 to 1 for full cycle)
float sunX = 85.0f;            // Sun X position (starts on right)
float sunY = 60.0f;            // Sun Y position
float moonX = 15.0f;           // Moon X position (on left)
float moonY = 60.0f;           // Moon Y position
bool sunVisible = true;        // Whether sun is visible in sky
bool moonVisible = false;      // Whether moon is visible in sky

// === HELICOPTER VARIABLES ===
float heliX = -20.0f; // Start off screen left
float heliY = 82.0f;  // Height
float heliBladeAngle = 0.0f;

// === PLAYER VARIABLES ===
float playerLegSwing = 0.0f; // For leg animation
float playerArmSwing = 0.0f; // For arm animation
float ballPassTime = 0.0f;   // For ball passing animation

void drawHelicopter(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(0.8f, 0.8f, 1.0f);

    // 1. Landing Skids (Lines)
    glColor3f(0.2f, 0.2f, 0.2f); // Dark Grey
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(-3, -2.5); glVertex2f(4, -2.5); // Bottom skid
    glVertex2f(-1, -1.5); glVertex2f(-2, -2.5); // Strut 1
    glVertex2f(2, -1.5);  glVertex2f(3, -2.5);  // Strut 2
    glEnd();

    // 2. Tail Boom
    glColor3f(0.8f, 0.1f, 0.1f); // Red
    glBegin(GL_POLYGON);
    glVertex2f(-1.5, 1);
    glVertex2f(-1.5, -1);
    glVertex2f(-10, -0.5); // Tail end
    glVertex2f(-10, 0.5);
    glEnd();

    // 3. Tail Rotor (Spinning)
    glPushMatrix();
    glTranslatef(-10, 0, 0);
    glRotatef(heliBladeAngle * 20.0f, 0, 0, 1); // Spin fast around Z
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2f(-0.2, 1.8); glVertex2f(0.2, 1.8);
    glVertex2f(0.2, -1.8); glVertex2f(-0.2, -1.8);
    glEnd();
    glPopMatrix();

    // 4. Main Body (Bubble/Oval)
    glColor3f(0.8f, 0.1f, 0.1f); // Red
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0); // Center
    for (int i = 0; i <= 360; i += 10) {
        float rad = i * 3.14159 / 180;
        glVertex2f(4 * cos(rad), 2.2 * sin(rad)); // Ellipse
    }
    glEnd();

    // 5. Cockpit Window
    glColor3f(0.6f, 0.8f, 1.0f); // Light Blue
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(1.5, 0.5);
    for (int i = -60; i <= 120; i += 10) {
        float rad = i * 3.14159 / 180;
        glVertex2f(1.0 + 2.8 * cos(rad), 0.5 + 1.5 * sin(rad));
    }
    glEnd();

    // 6. Main Rotor Mast
    glColor3f(0.1f, 0.1f, 0.1f);
    glLineWidth(2);
    glBegin(GL_LINES);
    glVertex2f(0, 2.2); glVertex2f(0, 3.2);
    glEnd();

    // 7. Main Rotor Blade (Spinning Illusion)
    // We simulate 3D spin by oscillating the width of the rectangle
    glColor3f(0.2f, 0.2f, 0.2f);
    float bladeWidth = 9.0f * sin(heliBladeAngle); 
    glBegin(GL_QUADS);
    glVertex2f(-bladeWidth, 3.2);
    glVertex2f(bladeWidth, 3.2);
    glVertex2f(bladeWidth, 3.5);
    glVertex2f(-bladeWidth, 3.5);
    glEnd();

    glPopMatrix();
}

// === PLAYER DRAWING FUNCTION ===
void drawPlayer(float x, float y, float r, float g, float b, float legOffset, float armOffset) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    
    // Head (circle at top)
    glColor3f(0.9f, 0.7f, 0.5f); // Skin tone
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 1.0f);
    for (int i = 0; i <= 360; i += 15) {
        float rad = i * 3.14159 / 180.0f;
        glVertex2f(0.3f * cosf(rad), 1.0f + 0.3f * sinf(rad));
    }
    glEnd();
    
    // Neck
    glColor3f(0.9f, 0.7f, 0.5f);
    glBegin(GL_POLYGON);
    glVertex2f(-0.1f, 0.75f);
    glVertex2f(0.1f, 0.75f);
    glVertex2f(0.1f, 0.5f);
    glVertex2f(-0.1f, 0.5f);
    glEnd();
    
    // Jersey/Body (torso)
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    glVertex2f(-0.35f, 0.5f);   // Left shoulder
    glVertex2f(0.35f, 0.5f);    // Right shoulder
    glVertex2f(0.35f, -0.1f);   // Right hip
    glVertex2f(-0.35f, -0.1f);  // Left hip
    glEnd();
    
    // Jersey number/stripe
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(-0.1f, 0.2f);
    glVertex2f(0.1f, 0.2f);
    glVertex2f(0.1f, -0.05f);
    glVertex2f(-0.1f, -0.05f);
    glEnd();
    
    // Left arm (with animation)
    glColor3f(0.9f, 0.7f, 0.5f); // Skin tone
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(-0.35f, 0.35f);
    float leftArmX = -0.35f - 0.35f + armOffset * 0.15f;
    float leftArmY = 0.35f - 0.3f;
    glVertex2f(leftArmX, leftArmY);
    glEnd();
    
    // Right arm (opposite animation)
    glBegin(GL_LINES);
    glVertex2f(0.35f, 0.35f);
    float rightArmX = 0.35f + 0.35f - armOffset * 0.15f;
    float rightArmY = 0.35f - 0.3f;
    glVertex2f(rightArmX, rightArmY);
    glEnd();
    
    // Left leg (thigh)
    glColor3f(0.2f, 0.2f, 0.2f); // Dark pants
    glLineWidth(4);
    glBegin(GL_LINES);
    glVertex2f(-0.15f, -0.1f);
    float leftThighX = -0.15f + legOffset * 0.12f;
    float leftThighY = -0.1f - 0.4f;
    glVertex2f(leftThighX, leftThighY);
    glEnd();
    
    // Left foot/shin
    glColor3f(0.1f, 0.1f, 0.1f); // Black shoes
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(leftThighX, leftThighY);
    glVertex2f(leftThighX + 0.05f, leftThighY - 0.3f);
    glEnd();
    
    // Right leg (thigh)
    glColor3f(0.2f, 0.2f, 0.2f); // Dark pants
    glLineWidth(4);
    glBegin(GL_LINES);
    glVertex2f(0.15f, -0.1f);
    float rightThighX = 0.15f - legOffset * 0.12f;
    float rightThighY = -0.1f - 0.4f;
    glVertex2f(rightThighX, rightThighY);
    glEnd();
    
    // Right foot/shin
    glColor3f(0.1f, 0.1f, 0.1f); // Black shoes
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(rightThighX, rightThighY);
    glVertex2f(rightThighX - 0.05f, rightThighY - 0.3f);
    glEnd();
    
    glPopMatrix();
}

// === DRAW SOCCER BALL ===
void drawFootball(float x, float y) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    
    // Main ball body (smaller sphere-like circle)
    glColor3f(1.0f, 1.0f, 1.0f);  // White
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= 360; i += 8) {
        float rad = i * 3.14159 / 180.0f;
        glVertex2f(0.6f * cosf(rad), 0.6f * sinf(rad));
    }
    glEnd();
    
    // Ball outline
    glColor3f(0.0f, 0.0f, 0.0f);  // Black
    glLineWidth(1.5);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i <= 360; i += 8) {
        float rad = i * 3.14159 / 180.0f;
        glVertex2f(0.6f * cosf(rad), 0.6f * sinf(rad));
    }
    glEnd();
    
    // Black pentagon patches (5 pentagons around the ball)
    glColor3f(0.0f, 0.0f, 0.0f);  // Black
    
    // Pentagon 1 - Top center
    glBegin(GL_POLYGON);
    for (int i = 0; i < 5; i++) {
        float angle = (i * 72.0f - 90.0f) * 3.14159 / 180.0f;
        glVertex2f(0.15f * cosf(angle), 0.4f + 0.15f * sinf(angle));
    }
    glEnd();
    
    // Pentagon 2 - Bottom left
    glBegin(GL_POLYGON);
    for (int i = 0; i < 5; i++) {
        float angle = (i * 72.0f + 30.0f) * 3.14159 / 180.0f;
        glVertex2f(-0.33f + 0.15f * cosf(angle), -0.18f + 0.15f * sinf(angle));
    }
    glEnd();
    
    // Pentagon 3 - Bottom right
    glBegin(GL_POLYGON);
    for (int i = 0; i < 5; i++) {
        float angle = (i * 72.0f + 150.0f) * 3.14159 / 180.0f;
        glVertex2f(0.33f + 0.15f * cosf(angle), -0.18f + 0.15f * sinf(angle));
    }
    glEnd();
    
    // Pentagon 4 - Left middle
    glBegin(GL_POLYGON);
    for (int i = 0; i < 5; i++) {
        float angle = (i * 72.0f + 270.0f) * 3.14159 / 180.0f;
        glVertex2f(-0.4f + 0.12f * cosf(angle), 0.08f + 0.12f * sinf(angle));
    }
    glEnd();
    
    // Pentagon 5 - Right middle
    glBegin(GL_POLYGON);
    for (int i = 0; i < 5; i++) {
        float angle = (i * 72.0f + 90.0f) * 3.14159 / 180.0f;
        glVertex2f(0.4f + 0.12f * cosf(angle), 0.08f + 0.12f * sinf(angle));
    }
    glEnd();
    
    // Black hexagon patches (between pentagons)
    glColor3f(0.0f, 0.0f, 0.0f);  // Black
    
    // Hexagon 1 - Top right
    glBegin(GL_POLYGON);
    for (int i = 0; i < 6; i++) {
        float angle = (i * 60.0f + 30.0f) * 3.14159 / 180.0f;
        glVertex2f(0.25f + 0.12f * cosf(angle), 0.15f + 0.12f * sinf(angle));
    }
    glEnd();
    
    // Hexagon 2 - Top left
    glBegin(GL_POLYGON);
    for (int i = 0; i < 6; i++) {
        float angle = (i * 60.0f + 150.0f) * 3.14159 / 180.0f;
        glVertex2f(-0.25f + 0.12f * cosf(angle), 0.15f + 0.12f * sinf(angle));
    }
    glEnd();
    
    // Hexagon 3 - Bottom
    glBegin(GL_POLYGON);
    for (int i = 0; i < 6; i++) {
        float angle = (i * 60.0f + 270.0f) * 3.14159 / 180.0f;
        glVertex2f(0.0f + 0.12f * cosf(angle), -0.3f + 0.12f * sinf(angle));
    }
    glEnd();
    
    glPopMatrix();
}
void drawSky()
{
    // Interpolated sky color - sky blue
    float r = skyFactor * 0.529f + (1 - skyFactor) * 0.0f;
    float g = skyFactor * 0.808f + (1 - skyFactor) * 0.0f;
    float b = skyFactor * 0.922f + (1 - skyFactor) * 0.0f;

    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex3f(0, 30, 0);
    glVertex3f(0, 100, 0);
    glVertex3f(100, 100, 0);
    glVertex3f(100, 30, 0);
    glEnd();
}


// === LOGIC FUNCTIONS ===

void idle() {

    // ===== AUTO DAY NIGHT TRANSITION (DISABLED - User controls via arrow keys and 'd' button) =====
    // Removed automatic transitions to keep sun/moon in fixed positions

    // Existing cloud movement
    if (xpos <= 100.0) {
        xpos += 0.005;
    }
    else {
        xpos = xpos - 190.0;
    }

    // HELICOPTER MOVEMENT
    heliX += 0.15f; // Move right
    if(heliX > 120.0f) {
        heliX = -20.0f; // Reset to left side
    }
    // Bobbing effect for helicopter
    heliY = 82.0f + sin(animationTime) * 1.5f; 
    
    // Rotate blades
    heliBladeAngle += 0.3f;
    if(heliBladeAngle > 360) heliBladeAngle = 0;

    // ANIMATION
    animationTime += 0.04f;
    if (animationTime > 6.28f) animationTime = 0.0f;
    
    // PLAYER LEG ANIMATION
    playerLegSwing = sinf(animationTime * 2.0f);
    
    // PLAYER ARM ANIMATION
    playerArmSwing = sinf(animationTime * 1.5f);
    
    // BALL PASSING ANIMATION (cycles every 3 seconds)
    ballPassTime = fmod(animationTime, 6.28f);

    glutPostRedisplay();
}

void key(int key, int x, int y) {
    switch (key)
    {
    case GLUT_KEY_DOWN:
    if (isDay) {
        sunY -= 2.0f;
        skyFactor -= SKY_STEP;

        if (sunY <= DAY_LIMIT) {
            // Switch to night
            isDay = false;
            sunVisible = false;
            moonVisible = true;

            moonX = 15.0f;   // opposite side
            moonY = 60.0f;
            skyFactor = 0.0f;
        }
    }
    else {
        moonY -= 2.0f;
        skyFactor += SKY_STEP;

        if (moonY <= DAY_LIMIT) {
            // Switch to day
            isDay = true;
            moonVisible = false;
            sunVisible = true;

            sunX = 85.0f;
            sunY = 60.0f;
            skyFactor = 1.0f;
        }
    }
    break;

    case GLUT_KEY_UP:
    if (isDay) {
        sunY += 2.0f;
        skyFactor += SKY_STEP;

        if (sunY > TOP_LIMIT) sunY = TOP_LIMIT;
        if (skyFactor > 1.0f) skyFactor = 1.0f;
    }
    else {
        moonY += 2.0f;
        skyFactor -= SKY_STEP;

        if (moonY > TOP_LIMIT) moonY = TOP_LIMIT;
        if (skyFactor < 0.0f) skyFactor = 0.0f;
    }
    break;
    case GLUT_KEY_LEFT:
        // LEFT arrow: Move sun/moon left
        if (isDay) {
            sunX -= 2.0f;
        } else {
            moonX -= 2.0f;
        }
        glutPostRedisplay();
        break;
    case GLUT_KEY_RIGHT:
        // RIGHT arrow: Move sun/moon right
        if (isDay) {
            sunX += 2.0f;
            // When sun reaches right edge, disappear and show moon on left
            if (sunX >= 90.0f) {
                sunVisible = false;
                moonVisible = true;
                moonX = 15.0f;
                moonY = 60.0f;
                isDay = false;
            }
        } else {
            moonX += 2.0f;
        }
        glutPostRedisplay();
        break;
    }
}

void handleKeypress(unsigned char key, int x, int y) {
    if (key == 'd' || key == 'D') {
        isDay = !isDay;
        
        if (isDay) {
            // Switch to day: show sun on right, hide moon
            sunVisible = true;
            moonVisible = false;
            sunX = 85.0f;
            sunY = 60.0f;
        } else {
            // Switch to night: hide sun, show moon on left
            sunVisible = false;
            moonVisible = true;
            moonX = 15.0f;
            moonY = 60.0f;
        }
        glutPostRedisplay();
    }
}


void circle(double x, double y)
{


    glBegin(GL_TRIANGLE_FAN);
        for(i=0;i<360;i++)
        {
            x=x+cos((i*3.14)/180)*s;
            y=y+sin((i*3.14)/180)*s;

            glVertex2d(x,y);

        }


    glEnd();

}

void drawCircle(float cx, float cy, float r, int num_segments)
{
    float theta = 3.1415926 * 2 / float(num_segments);
    float tangetial_factor = tanf(theta);//calculate the tangential factor

    float radial_factor = cosf(theta);//calculate the radial factor

    float x = r;//we start at angle = 0

    float y = 0;
    glLineWidth(2);
    glBegin(GL_LINE_LOOP);
    for (int ii = 0; ii < num_segments; ii++)
    {
        glVertex2f(x + cx, y + cy);//output vertex

        //calculate the tangential vector
        //remember, the radial vector is (x, y)
        //to get the tangential vector we flip those coordinates and negate one of them

        float tx = -y;
        float ty = x;

        //add the tangential vector

        x += tx * tangetial_factor;
        y += ty * tangetial_factor;

        //correct using the radial factor

        x *= radial_factor;
        y *= radial_factor;
    }
    glEnd();


}

void drawLineDDA(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;

    float steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

    float xInc = dx / steps;
    float yInc = dy / steps;

    float x = x1;
    float y = y1;

    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++)
    {
        glVertex2f(x, y);
        x += xInc;
        y += yInc;
    }
    glEnd();
}

void drawLineBresenham(int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int err = dx - dy;

    glBegin(GL_POINTS);
    while (true)
    {
        glVertex2i(x1, y1);

        if (x1 == x2 && y1 == y2)
            break;

        int e2 = 2 * err;
        if (e2 > -dy)
        {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx)
        {
            err += dx;
            y1 += sy;
        }
    }
    glEnd();
}

void display(void)
{
/* clear all pixels */
glClear (GL_COLOR_BUFFER_BIT);
/* draw white polygon (rectangle) with corners at
* (0.25, 0.25, 0.0) and (0.75, 0.75, 0.0)
*/
   glColor3f (0.0, 0.7, 0.2);


	glBegin(GL_QUADS);

	//Field
	glVertex3f(0.0f, 0.0f, 0.0f);
	glVertex3f(0.0f, 30.0f, 0.0f);
	glVertex3f(100.0f, 30.0f, 0.0f);
	glVertex3f(100.0f, 0.0f, 0.0f);

	glEnd();

	//Field

	//Square field

	glColor3f (1.0, 1.0, 1.0);

	glBegin(GL_LINES);

	glVertex3f(15.0f, 1.0f, 0.0f);
	glVertex3f(15.0f, 29.0f, 0.0f);

	glEnd();

	glBegin(GL_LINES);


	glVertex3f(15.0f, 29.0f, 0.0f);
	glVertex3f(85.0f, 29.0f, 0.0f);

	glEnd();

	glBegin(GL_LINES);


	glVertex3f(85.0f, 29.0f, 0.0f);
	glVertex3f(85.0f, 1.0f, 0.0f);

	glEnd();

	glBegin(GL_LINES);


	glVertex3f(85.0f, 1.0f, 0.0f);
	glVertex3f(15.0f, 1.0f, 0.0f);

	glEnd();

	//Square field end

    glBegin(GL_LINES);

    //Left Middle Square
	glVertex3f(15.0f, 19.5f, 0.0f);
	glVertex3f(18.0f, 19.5f, 0.0f);

	glVertex3f(15.0f, 11.5f, 0.0f);
	glVertex3f(18.0f, 11.5f, 0.0f);

	glVertex3f(18.0f, 19.5f, 0.0f);
    glVertex3f(18.0f, 11.5f, 0.0f);
    //Left Middle Square

    //Right Middle Square
    glVertex3f(85.0f, 19.5f, 0.0f);
	glVertex3f(82.0f, 19.5f, 0.0f);

	glVertex3f(85.0f, 11.5f, 0.0f);
	glVertex3f(82.0f, 11.5f, 0.0f);

	glVertex3f(82.0f, 19.5f, 0.0f);
    glVertex3f(82.0f, 11.5f, 0.0f);
    //Right Middle Square


    //Left big middle Square
    glVertex3f(15.0f, 24.0f, 0.0f);
    glVertex3f(25.0f, 24.0f, 0.0f);

    glVertex3f(15.0f, 7.0f, 0.0f);
    glVertex3f(25.0f, 7.0f, 0.0f);

    glVertex3f(25.0f, 24.0f, 0.0f);
    glVertex3f(25.0f, 7.0f, 0.0f);
    //Left big middle Square

    //Right big middle Square
    glVertex3f(85.0f, 24.0f, 0.0f);
    glVertex3f(75.0f, 24.0f, 0.0f);

    glVertex3f(85.0f, 7.0f, 0.0f);
    glVertex3f(75.0f, 7.0f, 0.0f);

    glVertex3f(75.0f, 24.0f, 0.0f);
    glVertex3f(75.0f, 7.0f, 0.0f);
    //Right big middle Square


    glColor3f(1.0f, 1.0f, 1.0f);
    drawLineDDA(50.0f, 1.0f, 50.0f, 29.0f);

	glEnd();


    //sky and sun and moon

    float r = (0.0f * (1 - dayNightFactor)) + (0.678f * dayNightFactor);
    float g = (0.0f * (1 - dayNightFactor)) + (0.847f * dayNightFactor);
    float b = (0.2f * (1 - dayNightFactor)) + (0.902f * dayNightFactor);

    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex3f(0.0f, 30.0f, 0.0f);
    glVertex3f(0.0f, 100.0f, 0.0f);
    glVertex3f(100.0f, 100.0f, 0.0f);
    glVertex3f(100.0f, 30.0f, 0.0f);
    glEnd();
    // Clamp sun/moon positions to sky area
    if (sunX < 5.0f) sunX = 5.0f;
    if (sunX > 95.0f) sunX = 95.0f;
    if (sunY < 35.0f) sunY = 35.0f;
    if (sunY > 95.0f) sunY = 95.0f;
    
    if (moonX < 5.0f) moonX = 5.0f;
    if (moonX > 95.0f) moonX = 95.0f;
    if (moonY < 35.0f) moonY = 35.0f;
    if (moonY > 95.0f) moonY = 95.0f;
    
    drawSky();

// Sun
if (sunVisible) {
    glColor3f(1.0, 0.7, 0.0);
    glPushMatrix();
    glTranslatef(sunX, sunY, 0);
    // Draw filled circle - larger and more smooth
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= 360; i += 2) {
        float angle = i * 3.14159f / 180.0f;
        float x = 3.5f * cosf(angle);
        float y = 3.5f * sinf(angle);
        glVertex2f(x, y);
    }
    glEnd();
    glPopMatrix();
}

// Moon
if (moonVisible) {
    glColor3f(0.9, 0.9, 1.0);
    glPushMatrix();
    glTranslatef(moonX, moonY, 0);
    // Draw filled circle - larger and more smooth
    glBegin(GL_TRIANGLE_FAN);
    for (int i = 0; i <= 360; i += 2) {
        float angle = i * 3.14159f / 180.0f;
        float x = 3.5f * cosf(angle);
        float y = 3.5f * sinf(angle);
        glVertex2f(x, y);
    }
    glEnd();
    glPopMatrix();
}

	//sky





    //Middle Circle
    glColor3f(1.0, 1.0, 1.0);
    drawCircle(50.0, 15.0, 5, 360);
    //Middle Circle

    //Left Circle
    glColor3f(1.0, 1.0, 1.0);
    drawCircle(25.0, 15.0, 3, 360);
    glColor3f (0.0, 0.7, 0.2);
    glBegin(GL_POLYGON);
    glVertex3f(20.0f, 24.0f, 0.0f);
    glVertex3f(24.9f, 24.0f, 0.0f);
    glVertex3f(24.9f, 10.0f, 0.0f);
    glVertex3f(20.0f, 10.0f, 0.0f);
    glEnd();
    //Left Circle

    //Right Circle
    glColor3f(1.0, 1.0, 1.0);
    drawCircle(75.0, 15.0, 3, 360);
    glColor3f (0.0, 0.7, 0.2);
    glBegin(GL_POLYGON);
    glVertex3f(80.0f, 24.0f, 0.0f);
    glVertex3f(75.0f, 24.0f, 0.0f);
    glVertex3f(75.0f, 10.0f, 0.0f);
    glVertex3f(80.0f, 10.0f, 0.0f);
    glEnd();
    //Right Circle

    //Road

    glBegin(GL_POLYGON);
    glColor3f(1.000, 0.871, 0.678);
    glVertex3f(0.0f, 0.0f, 0.0f);
    glVertex3f(5.0f, 30.0f, 0.0f);
    glVertex3f(3.0f, 30.0f, 0.0f);
    glVertex3f(0.0f, 11.0f, 0.0f);

    glEnd();

    glBegin(GL_POLYGON);
    glVertex3f(0.0f, 30.0f, 0.0f);
    glVertex3f(100.0f, 30.0f, 0.0f);
    glVertex3f(100.0f, 34.0f, 0.0f);
    glVertex3f(0.0f, 34.0f, 0.0f);
    glEnd();

    glColor3f(0.3, 0.3, 0.3);
    glBegin(GL_LINES);
    glColor3f(0.3f, 0.3f, 0.3f);
    drawLineBresenham(0, 34, 100, 34);


    glVertex3f(5.0f, 30.0f, 0.0f);
    glVertex3f(100.0f, 30.0f, 0.0f);

    glVertex3f(5.0f, 30.0f, 0.0f);
    glVertex3f(0.0f, 0.0f, 0.0f);

    glVertex3f(3.0f, 30.0f, 0.0f);
    glVertex3f(0.0f, 11.0f, 0.0f);

    glVertex3f(3.0f, 30.0f, 0.0f);
    glVertex3f(0.0f, 30.0f, 0.0f);

    glEnd();

    //wall-mosjid

    glColor3f(0.722, 0.525, 0.043);
    glBegin(GL_POLYGON);
    glVertex3f(42.5f, 34.0f, 0.0f);
    glVertex3f(42.5f, 37.0f, 0.0f);
    glVertex3f(62.5f, 37.0f, 0.0f);
    glVertex3f(62.5f, 34.0f, 0.0f);
    glEnd();

    glColor3f(0.502, 0.502, 0.502);
    glBegin(GL_POLYGON);
    glVertex3f(42.5f, 34.0f, 0.0f);
    glVertex3f(42.5f, 37.5f, 0.0f);
    glVertex3f(43.f, 37.5f, 0.0f);
    glVertex3f(43.f, 34.0f, 0.0f);
    glEnd();





    //Road


    //Mosjid
    glColor3f(0.467, 0.533, 0.600);
    glBegin(GL_QUADS);
    glVertex3f(65.0f, 34.0f, 0.0f);
    glVertex3f(55.0f, 34.0f, 0.0f);
    glVertex3f(52.0f, 45.0f, 0.0f);
    glVertex3f(68.0f, 45.0f, 0.0f);
    glEnd();

    glColor3f(0.827, 0.827, 0.827);
    glBegin(GL_QUADS);
    glVertex3f(69.0f, 45.0f, 0.0f);
    glVertex3f(51.0f, 45.0f, 0.0f);
    glVertex3f(51.0f, 47.0f, 0.0f);
    glVertex3f(69.0f, 47.0f, 0.0f);
    glEnd();

    glColor3f(0.184, 0.310, 0.310);
    glBegin(GL_LINES);
    glVertex3f(69.0f, 45.0f, 0.0f);
    glVertex3f(51.0f, 45.0f, 0.0f);

    glVertex3f(51.0f, 47.0f, 0.0f);
    glVertex3f(69.0f, 47.0f, 0.0f);

    glVertex3f(51.0f, 45.0f, 0.0f);
    glVertex3f(51.0f, 47.0f, 0.0f);

    glVertex3f(69.0f, 45.0f, 0.0f);
    glVertex3f(69.0f, 47.0f, 0.0f);
    glEnd();

    glColor3f(0.000, 0.000, 0.000);
    glBegin(GL_QUADS);
    glVertex3f(65.0f, 44.0f, 0.0f);
    glVertex3f(55.0f, 44.0f, 0.0f);
    glVertex3f(55.0f, 42.5f, 0.0f);
    glVertex3f(65.0f, 42.5f, 0.0f);
    glEnd();

    glColor3f(0.545, 0.271, 0.075);
    glBegin(GL_QUADS);
    glVertex3f(64.0f, 41.5f, 0.0f);
    glVertex3f(56.0f, 41.5f, 0.0f);
    glVertex3f(56.0f, 39.5f, 0.0f);
    glVertex3f(64.0f, 39.5f, 0.0f);
    glEnd();

    glColor3f(0.545, 0.271, 0.075);
    glBegin(GL_QUADS);
    glVertex3f(56.0f, 39.5f, 0.0f);
    glVertex3f(57.0f, 39.5f, 0.0f);
    glVertex3f(57.0f, 34.0f, 0.0f);
    glVertex3f(56.0f, 34.0f, 0.0f);
    glEnd();

    glColor3f(0.545, 0.271, 0.075);
    glBegin(GL_QUADS);
    glVertex3f(64.0f, 39.5f, 0.0f);
    glVertex3f(63.0f, 39.5f, 0.0f);
    glVertex3f(63.0f, 34.0f, 0.0f);
    glVertex3f(64.0f, 34.0f, 0.0f);
    glEnd();

    glColor3f(1.0, 1.0, 1.0);
    glBegin(GL_QUADS);
    glVertex3f(57.0f, 39.5f, 0.0f);
    glVertex3f(63.0f, 39.5f, 0.0f);
    glVertex3f(63.0f, 34.0f, 0.0f);
    glVertex3f(57.0f, 34.0f, 0.0f);
    glEnd();

    glColor3f(0.118, 0.565, 1.000);
    glBegin(GL_QUADS);
    glVertex3f(59.0f, 34.0f, 0.0f);
    glVertex3f(61.0f, 34.0f, 0.0f);
    glVertex3f(61.0f, 37.0f, 0.0f);
    glVertex3f(59.0f, 37.0f, 0.0f);
    glEnd();

    glBegin(GL_TRIANGLES);
    glVertex3f(59.0f, 37.0f, 0.0f);
    glVertex3f(61.0f, 37.0f, 0.0f);
    glVertex3f(60.0f, 38.5f, 0.0f);
    glEnd();

    glColor3f(0.804, 0.361, 0.361);
    glBegin(GL_QUADS);
    glVertex3f(67.0f, 34.0f, 0.0f);
    glVertex3f(53.0f, 34.0f, 0.0f);
    glVertex3f(53.0f, 35.0f, 0.0f);
    glVertex3f(67.0f, 35.0f, 0.0f);
    glEnd();
    //Mosjid

    //Tree Right
    glColor3f(0.545, 0.000, 0.000);
    glBegin(GL_QUADS);
    glVertex3f(80.0f, 34.1f, 0.0f);
    glVertex3f(81.5f, 34.1f, 0.0f);
    glVertex3f(81.5f, 40.0f, 0.0f);
    glVertex3f(80.0f, 40.0f, 0.0f);
    glEnd();

    glColor3f(0.0, 0.7, 0.2);
    glBegin(GL_TRIANGLES);
    glVertex3f(77.0f, 40.0f, 0.0f);
    glVertex3f(84.5f, 40.0f, 0.0f);
    glVertex3f(80.85f, 45.0f, 0.0f);
    glEnd();

    glColor3f(0.0, 0.7, 0.2);
    glBegin(GL_TRIANGLES);
    glVertex3f(77.0f, 42.0f, 0.0f);
    glVertex3f(84.5f, 42.0f, 0.0f);
    glVertex3f(80.85f, 47.0f, 0.0f);
    glEnd();

    glColor3f(0.0, 0.7, 0.2);
    glBegin(GL_TRIANGLES);
    glVertex3f(77.0f, 44.0f, 0.0f);
    glVertex3f(84.5f, 44.0f, 0.0f);
    glVertex3f(80.85f, 49.0f, 0.0f);
    glEnd();

    glColor3f(0.545, 0.000, 0.000);
    glBegin(GL_QUADS);
    glVertex3f(87.0f, 34.1f, 0.0f);
    glVertex3f(88.5f, 34.1f, 0.0f);
    glVertex3f(88.5f, 40.0f, 0.0f);
    glVertex3f(87.0f, 40.0f, 0.0f);
    glEnd();

    glColor3f(0.0, 0.7, 0.2);
    glBegin(GL_TRIANGLES);
    glVertex3f(84.0f, 40.0f, 0.0f);
    glVertex3f(91.5f, 40.0f, 0.0f);
    glVertex3f(87.5f, 45.0f, 0.0f);
    glEnd();

    glColor3f(0.0, 0.7, 0.2);
    glBegin(GL_TRIANGLES);
    glVertex3f(84.0f, 42.0f, 0.0f);
    glVertex3f(91.5f, 42.0f, 0.0f);
    glVertex3f(87.5f, 47.0f, 0.0f);
    glEnd();

    glColor3f(0.0, 0.7, 0.2);
    glBegin(GL_TRIANGLES);
    glVertex3f(84.0f, 44.0f, 0.0f);
    glVertex3f(91.5f, 44.0f, 0.0f);
    glVertex3f(87.5f, 49.0f, 0.0f);
    glEnd();


    glColor3f(0.545, 0.000, 0.000);
    glBegin(GL_QUADS);
    glVertex3f(92.0f, 34.1f, 0.0f);
    glVertex3f(93.5f, 34.1f, 0.0f);
    glVertex3f(93.5f, 43.0f, 0.0f);
    glVertex3f(92.0f, 43.0f, 0.0f);
    glEnd();

    glColor3f(0.0, 0.7, 0.2);
    glBegin(GL_TRIANGLES);
    glVertex3f(89.0f, 43.0f, 0.0f);
    glVertex3f(96.5f, 43.0f, 0.0f);
    glVertex3f(92.75f, 48.0f, 0.0f);
    glEnd();

    glColor3f(0.0, 0.7, 0.2);
    glBegin(GL_TRIANGLES);
    glVertex3f(89.0f, 45.0f, 0.0f);
    glVertex3f(96.5f, 45.0f, 0.0f);
    glVertex3f(92.75f, 50.0f, 0.0f);
    glEnd();

    glColor3f(0.0, 0.7, 0.2);
    glBegin(GL_TRIANGLES);
    glVertex3f(89.0f, 47.0f, 0.0f);
    glVertex3f(96.5f, 47.0f, 0.0f);
    glVertex3f(92.75f, 52.0f, 0.0f);
    glEnd();

    glColor3f(0.545, 0.000, 0.000);
    glBegin(GL_QUADS);
    glVertex3f(98.0f, 34.1f, 0.0f);
    glVertex3f(99.5f, 34.1f, 0.0f);
    glVertex3f(99.5f, 43.0f, 0.0f);
    glVertex3f(98.0f, 43.0f, 0.0f);
    glEnd();

    glColor3f(0.0, 0.7, 0.2);
    glBegin(GL_TRIANGLES);
    glVertex3f(95.0f, 43.0f, 0.0f);
    glVertex3f(102.5f, 43.0f, 0.0f);
    glVertex3f(98.75f, 48.0f, 0.0f);
    glEnd();

    glColor3f(0.0, 0.7, 0.2);
    glBegin(GL_TRIANGLES);
    glVertex3f(95.0f, 45.0f, 0.0f);
    glVertex3f(102.5f, 45.0f, 0.0f);
    glVertex3f(98.75f, 50.0f, 0.0f);
    glEnd();

    glColor3f(0.0, 0.7, 0.2);
    glBegin(GL_TRIANGLES);
    glVertex3f(95.0f, 47.0f, 0.0f);
    glVertex3f(102.5f, 47.0f, 0.0f);
    glVertex3f(98.75f, 52.0f, 0.0f);
    glEnd();
    //Tree Right

    //AB1
    glColor3f(0.0, 0.7, 0.2);
    glBegin(GL_POLYGON);
    glVertex3f(4.0f, 34.0f, 0.0f);
    glVertex3f(4.0f, 46.0f, 0.0f);
    glVertex3f(15.0f, 46.0f, 0.0f);
    glVertex3f(15.0f, 34.0f, 0.0f);
    glEnd();
    //line
    glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

	glVertex3f(4.0f, 34.0f, 0.0f);
	glVertex3f(4.0f, 46.0f, 0.0f);

    glVertex3f(4.0f, 34.0f, 0.0f);
	glVertex3f(15.0f, 34.0f, 0.0f);

	glVertex3f(15.0f, 34.0f, 0.0f);
	glVertex3f(15.0f, 46.0f, 0.0f);
	glEnd();


    glColor3f(1.0, 0.7, 0.2);

    glBegin(GL_POLYGON);
    glVertex3f(3.0f, 46.0f, 0.0f);
    glVertex3f(3.0f, 50.0f, 0.0f);
    glVertex3f(16.0f, 50.0f, 0.0f);
    glVertex3f(16.0f, 46.0f, 0.0f);

    glEnd();
    //chal-line
    glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

	glVertex3f(3.0f, 46.0f, 0.0f);
	glVertex3f(16.0f, 46.0f, 0.0f);

	glVertex3f(3.0f, 46.0f, 0.0f);
	glVertex3f(3.0f, 50.0f, 0.0f);

	glVertex3f(16.0f, 46.0f, 0.0f);
	glVertex3f(16.0f, 50.0f, 0.0f);

	glVertex3f(3.0f, 50.0f, 0.0f);
	glVertex3f(16.0f, 50.0f, 0.0f);
    glEnd();
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_POLYGON);
    glVertex3f(4.0f, 34.0f, 0.0f);
    glVertex3f(4.0f, 40.0f, 0.0f);
    glVertex3f(15.0f, 40.0f, 0.0f);
    glVertex3f(15.0f, 34.0f, 0.0f);
    glEnd();
    glColor3f(0.502, 0.502, 0.502);
    glBegin(GL_POLYGON);
    glVertex3f(4.0f, 40.0f, 0.0f);
    glVertex3f(4.0f, 46.0f, 0.0f);
    glVertex3f(15.0f, 46.0f, 0.0f);
    glVertex3f(15.0f, 40.0f, 0.0f);

    glEnd();

    //door
    glColor3f(0.118, 0.565, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(5.0f, 34.0f, 0.0f);
    glVertex3f(5.0f, 42.0f, 0.0f);
    glVertex3f(8.0f, 42.0f, 0.0f);
    glVertex3f(8.0f, 34.0f, 0.0f);
    glEnd();
    //line
    glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

	glVertex3f(5.0f, 34.0f, 0.0f);
	glVertex3f(5.0f, 42.0f, 0.0f);

	glVertex3f(5.0f, 42.0f, 0.0f);
	glVertex3f(8.0f, 42.0f, 0.0f);

	glVertex3f(8.0f, 42.0f, 0.0f);
	glVertex3f(8.0f, 34.0f, 0.0f);

	glVertex3f(6.5f, 42.0f, 0.0f);
	glVertex3f(6.5f, 34.0f, 0.0f);

	  glEnd();
	  //door2
    glColor3f(0.118, 0.565, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(14.0f, 34.0f, 0.0f);
    glVertex3f(14.0f, 42.0f, 0.0f);
    glVertex3f(11.0f, 42.0f, 0.0f);
    glVertex3f(11.0f, 34.0f, 0.0f);
    glEnd();
    //doorline2
    glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

	glVertex3f(14.0f, 34.0f, 0.0f);
	glVertex3f(14.0f, 42.0f, 0.0f);

	glVertex3f(14.0f, 42.0f, 0.0f);
	glVertex3f(11.0f, 42.0f, 0.0f);

	glVertex3f(11.0f, 42.0f, 0.0f);
	glVertex3f(11.0f, 34.0f, 0.0f);

	glVertex3f(12.5f, 42.0f, 0.0f);
	glVertex3f(12.5f, 34.0f, 0.0f);

	  glEnd();
	  //AB1

     glColor3f(1.0, 1.0, 1.0);
     glBegin(GL_POLYGON);
    glVertex3f(18.5f, 34.0f, 0.0f);
    glVertex3f(18.5f, 58.0f, 0.0f);
    glVertex3f(25.5f, 58.0f, 0.0f);
    glVertex3f(25.5f, 34.0f, 0.0f);
     glEnd();
     glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

	// AB1 building outline using Bresenham Line Algorithm
    glColor3f(0.0f, 0.0f, 0.0f);

    drawLineBresenham(4, 34, 15, 34);   // bottom
    drawLineBresenham(15, 34, 15, 46);  // right
    drawLineBresenham(15, 46, 4, 46);   // top
    drawLineBresenham(4, 46, 4, 34);    // left

    glEnd();

    glColor3f(0.245, 0.000, 0.00);
    glBegin(GL_POLYGON);
    glVertex3f(19.0f, 34.0f, 0.0f);
    glVertex3f(19.0f, 57.5f, 0.0f);
    glVertex3f(24.5f, 57.5f, 0.0f);
    glVertex3f(24.5f, 34.0f, 0.0f);
    glEnd();

  //ab1-windo
    glColor3f(1.0, 1.000, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(21.f, 53.5f, 0.0f);
    glVertex3f(21.f, 55.5f, 0.0f);
    glVertex3f(23.5f, 55.5f, 0.0f);
    glVertex3f(23.5f, 53.5f, 0.0f);

    glEnd();
     glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

	glVertex3f(21.5f, 53.5f, 0.0f);
	glVertex3f(21.5f, 55.55f, 0.0f);

	glVertex3f(22.f, 53.5f, 0.0f);
	glVertex3f(22.f, 55.55f, 0.0f);


	glVertex3f(22.5f, 53.5f, 0.0f);
	glVertex3f(22.5f, 55.55f, 0.0f);

	glVertex3f(23.f, 53.5f, 0.0f);
	glVertex3f(23.f, 55.5f, 0.0f);




    glEnd();



    glColor3f(1.0, 1.000, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(21.f, 50.5f, 0.0f);
    glVertex3f(21.f, 52.5f, 0.0f);
    glVertex3f(23.5f, 52.5f, 0.0f);
    glVertex3f(23.5f, 50.5f, 0.0f);

    glEnd();

     glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

	glVertex3f(21.5f, 50.5f, 0.0f);
	glVertex3f(21.5f, 52.55f, 0.0f);

	glVertex3f(22.f, 50.5f, 0.0f);
	glVertex3f(22.f, 52.55f, 0.0f);


	glVertex3f(22.5f, 50.5f, 0.0f);
	glVertex3f(22.5f, 52.55f, 0.0f);

	glVertex3f(23.f, 50.5f, 0.0f);
	glVertex3f(23.f, 52.55f, 0.0f);




	    glEnd();

    glColor3f(1.0, 1.000, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(21.f, 47.5f, 0.0f);
    glVertex3f(21.f, 49.5f, 0.0f);
    glVertex3f(23.5f, 49.5f, 0.0f);
    glVertex3f(23.5f, 47.5f, 0.0f);

    glEnd();

     glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

	glVertex3f(21.5f, 47.5f, 0.0f);
	glVertex3f(21.5f, 49.55f, 0.0f);

	glVertex3f(22.f, 47.5f, 0.0f);
	glVertex3f(22.f, 49.55f, 0.0f);


	glVertex3f(22.5f, 47.5f, 0.0f);
	glVertex3f(22.5f, 49.55f, 0.0f);

	glVertex3f(23.f, 47.5f, 0.0f);
	glVertex3f(23.f, 49.55f, 0.0f);




	    glEnd();

    glColor3f(1.0, 1.000, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(21.f, 44.5f, 0.0f);
    glVertex3f(21.f, 46.5f, 0.0f);
    glVertex3f(23.5f, 46.5f, 0.0f);
    glVertex3f(23.5f, 44.5f, 0.0f);

    glEnd();

    glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

	glVertex3f(21.5f, 44.5f, 0.0f);
	glVertex3f(21.5f, 46.55f, 0.0f);

	glVertex3f(22.f, 44.5f, 0.0f);
	glVertex3f(22.f, 46.55f, 0.0f);


	glVertex3f(22.5f, 44.5f, 0.0f);
	glVertex3f(22.5f, 46.55f, 0.0f);

	glVertex3f(23.f, 44.5f, 0.0f);
	glVertex3f(23.f, 46.55f, 0.0f);


glEnd();



    glColor3f(1.0, 1.000, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(21.f, 41.5f, 0.0f);
    glVertex3f(21.f, 43.5f, 0.0f);
    glVertex3f(23.5f, 43.5f, 0.0f);
    glVertex3f(23.5f, 41.5f, 0.0f);

    glEnd();
    glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

	glVertex3f(21.5f, 41.5f, 0.0f);
	glVertex3f(21.5f, 43.55f, 0.0f);

	glVertex3f(22.f, 41.5f, 0.0f);
	glVertex3f(22.f, 43.55f, 0.0f);


	glVertex3f(22.5f, 41.5f, 0.0f);
	glVertex3f(22.5f, 43.55f, 0.0f);

	glVertex3f(23.f, 41.5f, 0.0f);
	glVertex3f(23.f, 43.55f, 0.0f);


    glEnd();


  //ab1-secondpart
   glColor3f(1.0, 1.000, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(25.5f, 34.f, 0.0f);
    glVertex3f(25.5f, 58.f, 0.0f);
    glVertex3f(33.f, 57.5f, 0.0f);
    glVertex3f(33.f, 34.f,0.0f);

    glEnd();
    glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

    glVertex3f(25.55f, 34.f, 0.0f);
	glVertex3f(25.55f, 58.f, 0.0f);

   glEnd();


    glColor3f(0.245, 0.000, 0.00);
    glBegin(GL_POLYGON);
    glVertex3f(26.5f, 34.f, 0.0f);
    glVertex3f(26.5f, 56.5f, 0.0f);
    glVertex3f(33.f, 56.f, 0.0f);
    glVertex3f(33.f, 34.f,0.0f);

    glEnd();

    glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

    glVertex3f(25.5f, 58.f, 0.0f);
	glVertex3f(33.f, 57.5f, 0.0f);

   glEnd();

    glColor3f(1.0, 1.000, 1.00);
    glBegin(GL_POLYGON);
    glVertex3f(26.5f, 34.f, 0.0f);
    glVertex3f(26.5f, 54.5f, 0.0f);
    glVertex3f(31.f, 54.f, 0.0f);
    glVertex3f(32.f, 53.f, 0.0f);
    glVertex3f(32.f, 34.f,0.0f);

    glEnd();

    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(26.5f, 51.f, 0.0f);
    glVertex3f(26.5f, 53.5f, 0.0f);
    glVertex3f(30.f, 53.5f, 0.0f);
    glVertex3f(30.f, 51.f,0.0f);
    glEnd();

    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(26.5f, 48.f, 0.0f);
    glVertex3f(26.5f, 50.5f, 0.0f);
    glVertex3f(30.f,  50.5f, 0.0f);
    glVertex3f(30.f,  48.f,0.0f);
    glEnd();


    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(26.5f, 45.f, 0.0f);
    glVertex3f(26.5f, 47.5f, 0.0f);
    glVertex3f(30.f, 47.5f, 0.0f);
    glVertex3f(30.f, 45.f,0.0f);
    glEnd();

    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(26.5f, 42.f, 0.0f);
    glVertex3f(26.5f, 44.5f, 0.0f);
    glVertex3f(30.f, 44.5f, 0.0f);
    glVertex3f(30.f, 42.f,0.0f);
    glEnd();

    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(26.5f, 39.f, 0.0f);
    glVertex3f(26.5f, 41.5f, 0.0f);
    glVertex3f(30.f, 41.5f, 0.0f);
    glVertex3f(30.f, 39.f,0.0f);



    glEnd();

    glColor3f(0.118, 0.565, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(30.75f, 51.f, 0.0f);
    glVertex3f(30.75f, 53.5f, 0.0f);
    glVertex3f(31.75f, 53.f, 0.0f);
    glVertex3f(31.75f, 51.f,0.0f);



    glEnd();

    glColor3f(0.118, 0.565, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(30.75f, 48.f, 0.0f);
    glVertex3f(30.75f, 50.5f, 0.0f);
    glVertex3f(31.75f, 50.5f, 0.0f);
    glVertex3f(31.75f, 48.f,0.0f);



    glEnd();

    glColor3f(0.118, 0.565, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(30.75f, 45.f, 0.0f);
    glVertex3f(30.75f, 47.5f, 0.0f);
    glVertex3f(31.75f, 47.5f, 0.0f);
    glVertex3f(31.75f, 45.f,0.0f);



    glEnd();

    glColor3f(0.118, 0.565, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(30.75f, 42.f, 0.0f);
    glVertex3f(30.75f, 44.5f, 0.0f);
    glVertex3f(31.75f, 44.5f, 0.0f);
    glVertex3f(31.75f, 42.f,0.0f);



    glEnd();
    glColor3f(0.118, 0.565, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(30.75f, 39.f, 0.0f);
    glVertex3f(30.75f, 41.5f, 0.0f);
    glVertex3f(31.75f, 41.5f, 0.0f);
    glVertex3f(31.75f, 39.f,0.0f);



    glEnd();
        //ab1 3rd part
    glColor3f(1.0, 1.0, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(33.f, 37.f, 0.0f);
    glVertex3f(33.f, 57.5f, 0.0f);
    glVertex3f(42.f, 55.5f, 0.0f);
    glVertex3f(42.f, 37.f,0.0f);
   glEnd();

   glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

    glVertex3f(33.f, 57.5f, 0.0f);
	glVertex3f(42.f, 55.5f, 0.0f);

   glEnd();


    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(33.5f, 52.5f, 0.0f);
    glVertex3f(33.5f, 55.f, 0.0f);
    glVertex3f(37.f,  55.f, 0.0f);
    glVertex3f(37.f,  52.5f,0.0f);
    glEnd();

     glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(33.5f, 49.5f, 0.0f);
    glVertex3f(33.5f, 52.f, 0.0f);
    glVertex3f(37.f,  52.f, 0.0f);
    glVertex3f(37.f,  49.5f,0.0f);
    glEnd();

   glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(33.5f, 46.5f, 0.0f);
    glVertex3f(33.5f, 49.f, 0.0f);
    glVertex3f(37.f,  49.f, 0.0f);
    glVertex3f(37.f,  46.5f,0.0f);
    glEnd();

    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(33.5f, 43.5f, 0.0f);
    glVertex3f(33.5f, 46.f, 0.0f);
    glVertex3f(37.f,  46.f, 0.0f);
    glVertex3f(37.f,  43.5f,0.0f);
    glEnd();

    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(33.5f, 40.5f, 0.0f);
    glVertex3f(33.5f, 43.f, 0.0f);
    glVertex3f(37.f,  43.f, 0.0f);
    glVertex3f(37.f,  40.5f,0.0f);
    glEnd();

    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(33.5f, 37.5f, 0.0f);
    glVertex3f(33.5f, 40.f, 0.0f);
    glVertex3f(37.f,  40.f, 0.0f);
    glVertex3f(37.f,  37.5f,0.0f);
    glEnd();









    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(37.5f, 52.5f, 0.0f);
    glVertex3f(37.5f, 55.f, 0.0f);
    glVertex3f(41.f,  55.f, 0.0f);
    glVertex3f(41.f,  52.5f,0.0f);
    glEnd();

     glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(37.5f, 49.5f, 0.0f);
    glVertex3f(37.5f, 52.f, 0.0f);
    glVertex3f(41.f,  52.f, 0.0f);
    glVertex3f(41.f,  49.5f,0.0f);
    glEnd();

   glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(37.5f, 46.5f, 0.0f);
    glVertex3f(37.5f, 49.f, 0.0f);
    glVertex3f(41.f,  49.f, 0.0f);
    glVertex3f(41.f,  46.5f,0.0f);
    glEnd();

    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(37.5f, 43.5f, 0.0f);
    glVertex3f(37.5f, 46.f, 0.0f);
    glVertex3f(41.f,  46.f, 0.0f);
    glVertex3f(41.f,  43.5f,0.0f);
    glEnd();

    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(37.5f, 40.5f, 0.0f);
    glVertex3f(37.5f, 43.f, 0.0f);
    glVertex3f(41.f,  43.f, 0.0f);
    glVertex3f(41.f,  40.5f,0.0f);
    glEnd();

    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(37.5f, 37.5f, 0.0f);
    glVertex3f(37.5f, 40.f, 0.0f);
    glVertex3f(41.f,  40.f, 0.0f);
    glVertex3f(41.f,  37.5f,0.0f);
    glEnd();
    //ab1 part4


    glColor3f(1.0, 1.0, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(42.f, 37.f, 0.0f);
    glVertex3f(42.f, 55.5f, 0.0f);
    glVertex3f(46.f, 55.f, 0.0f);
    glVertex3f(46.f, 37.f,0.0f);

    glEnd();

    glColor3f(1.0, 1.0, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(42.f, 48.f, 0.0f);
    glVertex3f(42.f, 51.5f, 0.0f);
    glVertex3f(48.f, 51.5f, 0.0f);
    glVertex3f(48.f, 48.f,0.0f);

    glEnd();

    glColor3f(1.0, 1.0, 1.000);
    glBegin(GL_POLYGON);
    glVertex3f(42.f, 37.f, 0.0f);
    glVertex3f(42.f, 48.f, 0.0f);
    glVertex3f(50.f, 48.f, 0.0f);
    glVertex3f(50.f, 37.f,0.0f);

    glEnd();

    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(42.f, 48.f, 0.0f);
    glVertex3f(42.f, 51.5f, 0.0f);
    glVertex3f(47.5f, 51.5f, 0.0f);
    glVertex3f(47.5f, 48.f,0.0f);

    glEnd();

    glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(42.f, 44.f, 0.0f);
    glVertex3f(42.f, 47.5f, 0.0f);
    glVertex3f(49.5f, 47.5f, 0.0f);
    glVertex3f(49.5f, 44.f,0.0f);

    glEnd();

   glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(42.f, 40.f, 0.0f);
    glVertex3f(42.f, 43.5f, 0.0f);
    glVertex3f(49.5f, 43.5f, 0.0f);
    glVertex3f(49.5f, 40.f,0.0f);

   glEnd();


   glColor3f(.700, 0.000, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(42.f, 37.f, 0.0f);
    glVertex3f(42.f, 39.5f, 0.0f);
    glVertex3f(49.5f, 39.5f, 0.0f);
    glVertex3f(49.5f, 37.f,0.0f);

   glEnd();
   glColor3f(.000, 0.0, 0.000);

   glBegin(GL_LINES);

    glVertex3f(42.f, 55.5f, 0.0f);
	glVertex3f(46.f, 55.f, 0.0f);

   glEnd();

    glColor3f(.000, 0.0, 0.000);

   glBegin(GL_LINES);

    glVertex3f(46.f, 55.f, 0.0f);
	glVertex3f(46.f, 51.5f, 0.0f);

   glEnd();

      //get wall
    glColor3f(0.722, 0.525, 0.043);
    glBegin(GL_POLYGON);
    glVertex3f(15.0f, 34.0f, 0.0f);
    glVertex3f(15.0f, 37.0f, 0.0f);
    glVertex3f(35.5f, 37.0f, 0.0f);
    glVertex3f(35.5f, 34.0f, 0.0f);
    glEnd();
    //get gor

    glColor3f(.663, 0.663, 0.663);
    glBegin(GL_POLYGON);
    glVertex3f(31.0f, 34.0f, 0.0f);
    glVertex3f(31.0f, 40.0f, 0.0f);
    glVertex3f(35.0f, 40.0f, 0.0f);
    glVertex3f(35.0f, 34.0f, 0.0f);

    glEnd();
    //get-windo
    glColor3f(0.255, 0.412, 0.882);
    glBegin(GL_POLYGON);
    glVertex3f(32.5f, 35.0f, 0.0f);
    glVertex3f(32.5f, 38.0f, 0.0f);
    glVertex3f(33.5f, 38.0f, 0.0f);
    glVertex3f(33.5f, 35.0f, 0.0f);

    glEnd();
    glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

	glVertex3f(32.5f, 35.0f, 0.0f);
	glVertex3f(32.5f, 38.0f, 0.0f);

	glVertex3f(32.5f, 35.0f, 0.0f);
	glVertex3f(33.5f, 35.0f, 0.0f);

	glVertex3f(33.5f, 35.0f, 0.0f);
	glVertex3f(33.5f, 38.0f, 0.0f);

	glVertex3f(33.5f, 38.0f, 0.0f);
	glVertex3f(32.5f, 38.0f, 0.0f);

	glVertex3f(33.0f, 38.0f, 0.0f);
	glVertex3f(33.0f, 35.0f, 0.0f);

	  glEnd();

    glColor3f(0.0, 0.0, 0.0);
    glBegin(GL_POLYGON);
    glVertex3f(32.0f, 38.5f, 0.0f);
    glVertex3f(32.0f, 39.5f, 0.0f);
    glVertex3f(34.0f, 39.5f, 0.0f);
    glVertex3f(34.0f, 38.5f, 0.0f);

    glEnd();

     glColor3f(1.0, 1.0, 1.0);
    glBegin(GL_POLYGON);
    glVertex3f(32.5f, 38.75f, 0.0f);
    glVertex3f(32.5f, 39.5f, 0.0f);
    glVertex3f(33.5f, 39.5f, 0.0f);
    glVertex3f(33.5f, 38.75f, 0.0f);

    glEnd();
    glColor3f(0.184, 0.310, 0.310);
    glBegin(GL_POLYGON);
    glVertex3f(35.0f, 37.0f, 0.0f);
    glVertex3f(35.0f, 38.0f, 0.0f);
    glVertex3f(36.0f, 38.0f, 0.0f);
    glVertex3f(36.0f, 37.0f, 0.0f);

    glEnd();
    //get
    glColor3f(1.0, 1.0, 1.0);
    glBegin(GL_POLYGON);
    glVertex3f(35.5f, 34.0f, 0.0f);
    glVertex3f(35.5f, 37.0f, 0.0f);
    glVertex3f(42.5f, 37.0f, 0.0f);
    glVertex3f(42.5f, 34.0f, 0.0f);



    glEnd();
    //get line
    glColor3f (0.0, 0.0, 0.0);

	glBegin(GL_LINES);

	glVertex3f(35.5f, 34.0f, 0.0f);
	glVertex3f(35.5f, 37.0f, 0.0f);

	glVertex3f(35.5f, 34.0f, 0.0f);
	glVertex3f(42.5f, 34.0f, 0.0f);

	glVertex3f(42.5f, 34.0f, 0.0f);
	glVertex3f(42.5f, 37.0f, 0.0f);

	glVertex3f(42.5f, 37.0f, 0.0f);
	glVertex3f(35.5f, 37.0f, 0.0f);

	//get-line
	glVertex3f(35.0f, 34.0f, 0.0f);
	glVertex3f(35.0f, 37.0f, 0.0f);

	glVertex3f(35.5f, 34.0f, 0.0f);
	glVertex3f(35.5f, 37.0f, 0.0f);

	glVertex3f(36.f, 34.0f, 0.0f);
	glVertex3f(36.f, 37.0f, 0.0f);

	glVertex3f(36.5f, 34.0f, 0.0f);
	glVertex3f(36.5f, 37.0f, 0.0f);

	glVertex3f(37.0f, 34.0f, 0.0f);
	glVertex3f(37.0f, 37.0f, 0.0f);

	glVertex3f(37.5f, 34.0f, 0.0f);
	glVertex3f(37.5f, 37.0f, 0.0f);

	glVertex3f(38.f, 34.0f, 0.0f);
	glVertex3f(38.f, 37.0f, 0.0f);

	glVertex3f(38.5f, 34.0f, 0.0f);
	glVertex3f(38.5f, 37.0f, 0.0f);

	glVertex3f(39.f, 34.0f, 0.0f);
	glVertex3f(39.f, 37.0f, 0.0f);

	glVertex3f(39.5f, 34.0f, 0.0f);
	glVertex3f(39.5f, 37.0f, 0.0f);

	glVertex3f(40.0f, 34.0f, 0.0f);
	glVertex3f(40.0f, 37.0f, 0.0f);

  glVertex3f(40.5f, 34.0f, 0.0f);
	glVertex3f(40.5f, 37.0f, 0.0f);

	glVertex3f(41.0f, 34.0f, 0.0f);
	glVertex3f(41.0f, 37.0f, 0.0f);

	glVertex3f(41.5f, 34.0f, 0.0f);
	glVertex3f(41.5f, 37.0f, 0.0f);


	glVertex3f(42.0f, 34.0f, 0.0f);
	glVertex3f(42.0f, 37.0f, 0.0f);

	 glVertex3f(42.5f, 37.0f, 0.0f);
	 glVertex3f(35.5f, 34.0f, 0.0f);

	 glVertex3f(35.5f, 37.0f, 0.0f);
	  glVertex3f(42.5f, 34.0f, 0.0f);



	  glEnd();


	  //small-tree
	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(7.f, 29.5f, 0.0f);
    glVertex3f(6.f, 30.5f, 0.0f);
    glVertex3f(6.5f, 31.f, 0.0f);
    glVertex3f(7.f, 33.5f, 0.0f);
    glVertex3f(8.f, 32.5f, 0.0f);
    glVertex3f(9.f, 30.5f, 0.0f);
    glVertex3f(9.f, 29.5f, 0.0f);

  glEnd();

  glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(7.5f, 29.0f, 0.0f);
	glVertex3f(7.f, 30.5f, 0.0f);

	glVertex3f(7.5f, 29.0f, 0.0f);
	glVertex3f(7.5f, 30.5f, 0.0f);

	glVertex3f(7.5f, 29.0f, 0.0f);
	glVertex3f(8.f, 30.5f, 0.0f);

  glEnd();
  //smalltre-2


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(13.f, 29.5f, 0.0f);
    glVertex3f(12.f, 30.5f, 0.0f);
    glVertex3f(12.5f, 31.f, 0.0f);
    glVertex3f(13.f, 33.5f, 0.0f);
    glVertex3f(14.f, 32.5f, 0.0f);
    glVertex3f(15.f, 30.5f, 0.0f);
    glVertex3f(15.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(13.5f, 29.0f, 0.0f);
	glVertex3f(13.f, 30.5f, 0.0f);

	glVertex3f(13.5f, 29.0f, 0.0f);
	glVertex3f(13.5f, 30.5f, 0.0f);

	glVertex3f(13.5f, 29.0f, 0.0f);
	glVertex3f(14.f, 30.5f, 0.0f);

  glEnd();

  //smalltre-3


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(19.f, 29.5f, 0.0f);
    glVertex3f(18.f, 30.5f, 0.0f);
    glVertex3f(18.5f, 31.f, 0.0f);
    glVertex3f(19.f, 33.5f, 0.0f);
    glVertex3f(20.f, 32.5f, 0.0f);
    glVertex3f(21.f, 30.5f, 0.0f);
    glVertex3f(21.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(19.5f, 29.0f, 0.0f);
	glVertex3f(19.f, 30.5f, 0.0f);

	glVertex3f(19.5f, 29.0f, 0.0f);
	glVertex3f(19.5f, 30.5f, 0.0f);

	glVertex3f(19.5f, 29.0f, 0.0f);
	glVertex3f(20.f, 30.5f, 0.0f);

  glEnd();


  //smalltre-4


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(25.f, 29.5f, 0.0f);
    glVertex3f(24.f, 30.5f, 0.0f);
    glVertex3f(24.5f, 31.f, 0.0f);
    glVertex3f(25.f, 33.5f, 0.0f);
    glVertex3f(26.f, 32.5f, 0.0f);
    glVertex3f(27.f, 30.5f, 0.0f);
    glVertex3f(27.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(25.5f, 29.0f, 0.0f);
	glVertex3f(25.f, 30.5f, 0.0f);

	glVertex3f(25.5f, 29.0f, 0.0f);
	glVertex3f(25.5f, 30.5f, 0.0f);

	glVertex3f(25.5f, 29.0f, 0.0f);
	glVertex3f(26.f, 30.5f, 0.0f);

  glEnd();


//smalltre-5


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(31.f, 29.5f, 0.0f);
    glVertex3f(30.f, 30.5f, 0.0f);
    glVertex3f(30.5f, 31.f, 0.0f);
    glVertex3f(31.f, 33.5f, 0.0f);
    glVertex3f(32.f, 32.5f, 0.0f);
    glVertex3f(33.f, 30.5f, 0.0f);
    glVertex3f(33.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(31.5f, 29.0f, 0.0f);
	glVertex3f(31.f, 30.5f, 0.0f);

	glVertex3f(31.5f, 29.0f, 0.0f);
	glVertex3f(31.5f, 30.5f, 0.0f);

	glVertex3f(31.5f, 29.0f, 0.0f);
	glVertex3f(32.f, 30.5f, 0.0f);

  glEnd();




//smalltre-6


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(37.f, 29.5f, 0.0f);
    glVertex3f(36.f, 30.5f, 0.0f);
    glVertex3f(36.5f, 31.f, 0.0f);
    glVertex3f(37.f, 33.5f, 0.0f);
    glVertex3f(38.f, 32.5f, 0.0f);
    glVertex3f(39.f, 30.5f, 0.0f);
    glVertex3f(39.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(37.5f, 29.0f, 0.0f);
	glVertex3f(37.f, 30.5f, 0.0f);

	glVertex3f(37.5f, 29.0f, 0.0f);
	glVertex3f(37.5f, 30.5f, 0.0f);

	glVertex3f(37.5f, 29.0f, 0.0f);
	glVertex3f(38.f, 30.5f, 0.0f);

  glEnd();


//smalltre-7


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(43.f, 29.5f, 0.0f);
    glVertex3f(42.f, 30.5f, 0.0f);
    glVertex3f(42.5f, 31.f, 0.0f);
    glVertex3f(43.f, 33.5f, 0.0f);
    glVertex3f(44.f, 32.5f, 0.0f);
    glVertex3f(45.f, 30.5f, 0.0f);
    glVertex3f(45.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(43.5f, 29.0f, 0.0f);
	glVertex3f(43.f, 30.5f, 0.0f);

	glVertex3f(43.5f, 29.0f, 0.0f);
	glVertex3f(43.5f, 30.5f, 0.0f);

	glVertex3f(43.5f, 29.0f, 0.0f);
	glVertex3f(44.f, 30.5f, 0.0f);

  glEnd();


//smalltre-8


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(49.f, 29.5f, 0.0f);
    glVertex3f(48.f, 30.5f, 0.0f);
    glVertex3f(48.5f, 31.f, 0.0f);
    glVertex3f(49.f, 33.5f, 0.0f);
    glVertex3f(50.f, 32.5f, 0.0f);
    glVertex3f(51.f, 30.5f, 0.0f);
    glVertex3f(51.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(49.5f, 29.0f, 0.0f);
	glVertex3f(49.f, 30.5f, 0.0f);

	glVertex3f(49.5f, 29.0f, 0.0f);
	glVertex3f(49.5f, 30.5f, 0.0f);

	glVertex3f(49.5f, 29.0f, 0.0f);
	glVertex3f(50.f, 30.5f, 0.0f);

  glEnd();


  //smalltre-9


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(55.f, 29.5f, 0.0f);
    glVertex3f(54.f, 30.5f, 0.0f);
    glVertex3f(54.5f, 31.f, 0.0f);
    glVertex3f(55.f, 33.5f, 0.0f);
    glVertex3f(56.f, 32.5f, 0.0f);
    glVertex3f(57.f, 30.5f, 0.0f);
    glVertex3f(57.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(55.5f, 29.0f, 0.0f);
	glVertex3f(55.f, 30.5f, 0.0f);

	glVertex3f(55.5f, 29.0f, 0.0f);
	glVertex3f(55.5f, 30.5f, 0.0f);

	glVertex3f(55.5f, 29.0f, 0.0f);
	glVertex3f(56.f, 30.5f, 0.0f);

  glEnd();




//smalltre-10


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(61.f, 29.5f, 0.0f);
    glVertex3f(60.f, 30.5f, 0.0f);
    glVertex3f(60.5f, 31.f, 0.0f);
    glVertex3f(61.f, 33.5f, 0.0f);
    glVertex3f(62.f, 32.5f, 0.0f);
    glVertex3f(63.f, 30.5f, 0.0f);
    glVertex3f(63.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(61.5f, 29.0f, 0.0f);
	glVertex3f(61.f, 30.5f, 0.0f);

	glVertex3f(61.5f, 29.0f, 0.0f);
	glVertex3f(61.5f, 30.5f, 0.0f);

	glVertex3f(61.5f, 29.0f, 0.0f);
	glVertex3f(62.f, 30.5f, 0.0f);

  glEnd();


  //smalltre-11


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(67.f, 29.5f, 0.0f);
    glVertex3f(66.f, 30.5f, 0.0f);
    glVertex3f(66.5f, 31.f, 0.0f);
    glVertex3f(67.f, 33.5f, 0.0f);
    glVertex3f(68.f, 32.5f, 0.0f);
    glVertex3f(69.f, 30.5f, 0.0f);
    glVertex3f(69.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(67.5f, 29.0f, 0.0f);
	glVertex3f(67.f, 30.5f, 0.0f);

	glVertex3f(67.5f, 29.0f, 0.0f);
	glVertex3f(67.5f, 30.5f, 0.0f);

	glVertex3f(67.5f, 29.0f, 0.0f);
	glVertex3f(68.f, 30.5f, 0.0f);

  glEnd();


//smalltre-12


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(73.f, 29.5f, 0.0f);
    glVertex3f(72.f, 30.5f, 0.0f);
    glVertex3f(72.5f, 31.f, 0.0f);
    glVertex3f(73.f, 33.5f, 0.0f);
    glVertex3f(74.f, 32.5f, 0.0f);
    glVertex3f(75.f, 30.5f, 0.0f);
    glVertex3f(75.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(73.5f, 29.0f, 0.0f);
	glVertex3f(73.f, 30.5f, 0.0f);

	glVertex3f(73.5f, 29.0f, 0.0f);
	glVertex3f(73.5f, 30.5f, 0.0f);

	glVertex3f(73.5f, 29.0f, 0.0f);
	glVertex3f(74.f, 30.5f, 0.0f);

  glEnd();

//smalltre-13


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(79.f, 29.5f, 0.0f);
    glVertex3f(78.f, 30.5f, 0.0f);
    glVertex3f(78.5f, 31.f, 0.0f);
    glVertex3f(79.f, 33.5f, 0.0f);
    glVertex3f(80.f, 32.5f, 0.0f);
    glVertex3f(81.f, 30.5f, 0.0f);
    glVertex3f(81.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(79.5f, 29.0f, 0.0f);
	glVertex3f(79.f, 30.5f, 0.0f);

	glVertex3f(79.5f, 29.0f, 0.0f);
	glVertex3f(79.5f, 30.5f, 0.0f);

	glVertex3f(79.5f, 29.0f, 0.0f);
	glVertex3f(80.f, 30.5f, 0.0f);

  glEnd();

//smalltre-14


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(85.f, 29.5f, 0.0f);
    glVertex3f(84.f, 30.5f, 0.0f);
    glVertex3f(84.5f, 31.f, 0.0f);
    glVertex3f(85.f, 33.5f, 0.0f);
    glVertex3f(86.f, 32.5f, 0.0f);
    glVertex3f(87.f, 30.5f, 0.0f);
    glVertex3f(87.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(85.5f, 29.0f, 0.0f);
	glVertex3f(85.f, 30.5f, 0.0f);

	glVertex3f(85.5f, 29.0f, 0.0f);
	glVertex3f(85.5f, 30.5f, 0.0f);

	glVertex3f(85.5f, 29.0f, 0.0f);
	glVertex3f(86.f, 30.5f, 0.0f);

  glEnd();

  //smalltre-15


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(91.f, 29.5f, 0.0f);
    glVertex3f(90.f, 30.5f, 0.0f);
    glVertex3f(90.5f, 31.f, 0.0f);
    glVertex3f(91.f, 33.5f, 0.0f);
    glVertex3f(92.f, 32.5f, 0.0f);
    glVertex3f(93.f, 30.5f, 0.0f);
    glVertex3f(93.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(91.5f, 29.0f, 0.0f);
	glVertex3f(91.f, 30.5f, 0.0f);

	glVertex3f(91.5f, 29.0f, 0.0f);
	glVertex3f(91.5f, 30.5f, 0.0f);

	glVertex3f(91.5f, 29.0f, 0.0f);
	glVertex3f(92.f, 30.5f, 0.0f);

  glEnd();

    //smalltre-16


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(97.f, 29.5f, 0.0f);
    glVertex3f(96.f, 30.5f, 0.0f);
    glVertex3f(96.5f, 31.f, 0.0f);
    glVertex3f(97.f, 33.5f, 0.0f);
    glVertex3f(98.f, 32.5f, 0.0f);
    glVertex3f(99.f, 30.5f, 0.0f);
    glVertex3f(99.f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(97.5f, 29.0f, 0.0f);
	glVertex3f(97.f, 30.5f, 0.0f);

	glVertex3f(97.5f, 29.0f, 0.0f);
	glVertex3f(97.5f, 30.5f, 0.0f);

	glVertex3f(97.5f, 29.0f, 0.0f);
	glVertex3f(98.f, 30.5f, 0.0f);

  glEnd();

    //smalltre-left


	  glColor3f(0.000, 0.502, 0.000);
    glBegin(GL_POLYGON);
    glVertex3f(1.75f, 29.5f, 0.0f);
    glVertex3f(0.75f, 30.5f, 0.0f);
    glVertex3f(1.25f, 31.f, 0.0f);
    glVertex3f(1.75f, 33.5f, 0.0f);
    glVertex3f(2.75f, 32.5f, 0.0f);
    glVertex3f(3.75f, 30.5f, 0.0f);
    glVertex3f(3.75f, 29.5f, 0.0f);

  glEnd();

   glColor3f (0.184, 0.310, 0.310);

	glBegin(GL_LINES);

	glVertex3f(2.25f, 29.0f, 0.0f);
	glVertex3f(1.75f, 30.5f, 0.0f);

	glVertex3f(2.25f, 29.0f, 0.0f);
	glVertex3f(2.25f, 30.5f, 0.0f);

	glVertex3f(2.25f, 29.0f, 0.0f);
	glVertex3f(2.75f, 30.5f, 0.0f);

  glEnd();


    //Cloud with 3D effect
    glPushMatrix();
    glTranslatef(xpos, 0.0, 0.0);
    
    // Draw cloud group 1 (left side)
    // Shadow/depth layer (darker)
    glColor3f(0.8, 0.8, 0.85);
    circle(15.0, 70.0);
    circle(17.0, 67.0);
    circle(13.0, 67.0);
    
    // Main cloud layer (lighter - on top)
    glColor3f(1.0, 0.98, 0.98);
    circle(15.0, 71.0);
    circle(17.0, 68.0);
    circle(13.0, 68.0);
    
    // Highlight (brightest - top of cloud)
    glColor3f(1.0, 1.0, 1.0);
    circle(15.0, 71.5);
    circle(17.0, 68.5);

    // Draw cloud group 2 (right side)
    // Shadow/depth layer
    glColor3f(0.8, 0.8, 0.85);
    circle(85.0, 70.0);
    circle(83.0, 67.0);
    circle(87.0, 67.0);
    
    // Main cloud layer
    glColor3f(1.0, 0.98, 0.98);
    circle(85.0, 71.0);
    circle(83.0, 68.0);
    circle(87.0, 68.0);
    
    // Highlight
    glColor3f(1.0, 1.0, 1.0);
    circle(85.0, 71.5);
    circle(83.0, 68.5);

    // Draw cloud group 3 (center top)
    // Shadow/depth layer
    glColor3f(0.8, 0.8, 0.85);
    circle(40.0, 80.0);
    circle(42.0, 77.0);
    circle(38.0, 77.0);
    
    // Main cloud layer
    glColor3f(1.0, 0.98, 0.98);
    circle(40.0, 81.0);
    circle(42.0, 78.0);
    circle(38.0, 78.0);
    
    // Highlight
    glColor3f(1.0, 1.0, 1.0);
    circle(40.0, 81.5);
    circle(42.0, 78.5);

    // Draw cloud group 4 (center top right)
    // Shadow/depth layer
    glColor3f(0.8, 0.8, 0.85);
    circle(60.0, 80.0);
    circle(62.0, 77.0);
    circle(58.0, 77.0);
    
    // Main cloud layer
    glColor3f(1.0, 0.98, 0.98);
    circle(60.0, 81.0);
    circle(62.0, 78.0);
    circle(58.0, 78.0);
    
    // Highlight
    glColor3f(1.0, 1.0, 1.0);
    circle(60.0, 81.5);
    circle(62.0, 78.5);
    
    glPopMatrix();
    //Cloud

    // === DRAW FOOTBALL PLAYERS ON FIELD ===
    // RED TEAM (Left side) - Formation: 1 GK + 3 Defenders + 3 Strikers
    
    // Goalkeeper (back, center)
    drawPlayer(20.0f, 15.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    
    // Defenders (3 players - in defensive line)
    drawPlayer(28.0f, 10.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f);    // Left Defender
    drawPlayer(28.0f, 15.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f);    // Center Defender
    drawPlayer(28.0f, 20.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f);    // Right Defender
    
    // Strikers (3 players - attacking positions)
    drawPlayer(38.0f, 8.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f);     // Left Striker
    drawPlayer(38.0f, 15.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f);    // Center Striker
    drawPlayer(38.0f, 22.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f);    // Right Striker
    
    // BLUE TEAM (Right side) - Formation: 1 GK + 3 Defenders + 3 Strikers
    
    // Goalkeeper (back, center)
    drawPlayer(80.0f, 15.0f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f);
    
    // Defenders (3 players - in defensive line)
    drawPlayer(72.0f, 10.0f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f);    // Left Defender
    drawPlayer(72.0f, 15.0f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f);    // Center Defender
    drawPlayer(72.0f, 20.0f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f);    // Right Defender
    
    // Strikers (3 players - attacking positions)
    drawPlayer(62.0f, 8.0f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f);     // Left Striker
    drawPlayer(62.0f, 15.0f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f);    // Center Striker
    drawPlayer(62.0f, 22.0f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f);    // Right Striker
    
    // === END FOOTBALL PLAYERS ===
    
    // === DRAW FOOTBALL IN CENTER ===
    drawFootball(50.0f, 15.0f);
    // === END FOOTBALL ===

    // Draw helicopter
    drawHelicopter(heliX, heliY);

glFlush ();
}


void init (void)
{
/* select clearing (background) color */
glClearColor (0.0, 0.0, 0.0, 0.0);
/* initialize viewing values */
glMatrixMode(GL_PROJECTION);
glLoadIdentity();
glOrtho(0.0, 100.0, 0.0, 100.0, -10.0, 10.0);
}
/*
* Declare initial window size, position, and display mode
* (single buffer and RGBA). Open window with "hello"
* in its title bar. Call initialization routines.
* Register callback function to display graphics.
* Enter main loop and process events.
*/
int main(int argc, char** argv)
{
glutInit(&argc, argv);
glutInitDisplayMode (GLUT_SINGLE | GLUT_RGB);
glutInitWindowSize (1200, 700);
glutInitWindowPosition (100, 100);
glutCreateWindow ("Green Campus");
init ();
glutDisplayFunc(display);
glutSpecialFunc(key);
glutIdleFunc(idle);
glutKeyboardFunc(handleKeypress);
glutMainLoop();
return 0;
}
