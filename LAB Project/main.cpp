#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <math.h>

// display size
// x = 0 -> 300
// y = 0 -> 200

float planeX = -150;
float planeY = 80;

float birdX[5] = {50, 120, 180, 240, 300};
float birdY[5] = {160, 170, 150, 180, 165};
float birdScale[5] = {1.0, 0.9, 1.1, 0.8, 1.0};

float bladeAngle = 0.0f;
float cloudSpeed = 0.3f;

int isNight = 0;
int isJungle = 0;
int isCrash = 0;

float treeX[12] =
{
    10,35,60,85,
    120,140,165,190,
    215,240,265,290
};

float treeY[12] =
{
    20,55,35,75,
    40,65,25,85,
    50,70,30,60
};

float cloudX[6] =
{
    20,120,200,
    260,80,170
};

float cloudY[6] =
{
    150,170,140,
    160,180,155
};

void init()
{
    glClearColor(0,0,0,1);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(0,300,0,200);
}

// circle
void drawCircle(float cx,float cy,float r) //position x y and radious
{
    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(cx,cy);

    for(int i=0;i<=100;i++)
    {
        float angle = 2 * 3.1416f * i / 100; //using angal
//
        glVertex2f(cx + r*cos(angle),cy + r*sin(angle)); //x and y point to drow circle
    }

    glEnd();
}

// stars
void drawStars()
{
    glColor3f(1,1,1);

    for(int i=0;i<40;i++)
    {
        float x = (i*17)%300;
        float y = 140 + (i*13)%60;

        drawCircle(x,y,1);//position x y and radious
    }
}

void Bird()
{
    glBegin(GL_LINES);

    // left wing
    glVertex2f(0, 0);
    glVertex2f(-5, 3);

    glVertex2f(-5, 3);
    glVertex2f(-10, 0);

    // right wing
    glVertex2f(0, 0);
    glVertex2f(5, 3);

    glVertex2f(5, 3);
    glVertex2f(10, 0);

    glEnd();
}

// cloud
void Cloud()
{
    glColor3f(1,1,1);

    drawCircle(0,0,7);
    drawCircle(10,5,8);
    drawCircle(20,0,6);
    drawCircle(10,-5,7);
    drawCircle(25,3,5);
}

// tree
void Tree()
{
    glPushMatrix();

    glScalef(0.5f,0.5f,1);



    glColor3f(0.0f,0.65f,0.0f);

    glBegin(GL_POLYGON); // tree trunk

        glVertex2f(205,90);
        glVertex2f(225,80);
        glVertex2f(230,60);
        glVertex2f(220,45);
        glVertex2f(205,40);
        glVertex2f(190,45);
        glVertex2f(180,60);
        glVertex2f(185,80);

    glEnd();

    glColor3f(0.55f,0.27f,0.07f); //tree green

    glBegin(GL_POLYGON);

        glVertex2f(200,20);
        glVertex2f(210,20);
        glVertex2f(210,55);
        glVertex2f(200,55);

    glEnd();

    glPopMatrix();
}

// hills
void drawHills()
{
    glColor3f(0.0f,0.25f,0.0f);

    glBegin(GL_POLYGON);

        glVertex2f(0,0);

        glVertex2f(0,120);
        glVertex2f(40,150);
        glVertex2f(80,130);

        glVertex2f(120,170);
        glVertex2f(170,135);

        glVertex2f(220,160);
        glVertex2f(260,140);

        glVertex2f(300,150);
        glVertex2f(300,0);

    glEnd();

    glColor3f(0.0f,0.40f,0.0f);

    glBegin(GL_POLYGON);

        glVertex2f(0,0);

        glVertex2f(0,80);
        glVertex2f(60,120);
        glVertex2f(100,90);

        glVertex2f(170,140);
        glVertex2f(230,100);

        glVertex2f(300,120);
        glVertex2f(300,0);

    glEnd();

    glColor3f(0.0f,0.55f,0.0f);

    glBegin(GL_POLYGON);

        glVertex2f(0,0);

        glVertex2f(0,50);
        glVertex2f(50,80);
        glVertex2f(90,60);

        glVertex2f(140,110);
        glVertex2f(190,70);

        glVertex2f(250,90);
        glVertex2f(300,60);

        glVertex2f(300,0);

    glEnd();
}

// windmill
void Windmill()
{
    glPushMatrix();

    // tower
    glColor3f(0.7f, 0.7f, 0.7f);
    glBegin(GL_POLYGON);
        glVertex2f(-3, 0);
        glVertex2f(3, 0);
        glVertex2f(3, 40);
        glVertex2f(-3, 40);
    glEnd();

    // move to top
    glTranslatef(0, 40, 0);

    // hub
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_POLYGON);
        glVertex2f(-2, -2);
        glVertex2f(2, -2);
        glVertex2f(2, 2);
        glVertex2f(-2, 2);
    glEnd();

    // ROTATION
    glRotatef(bladeAngle, 0, 0, 1); //rotate the blade using bladeAngle update

    glColor3f(1, 1, 1);

    // blade UP
    glBegin(GL_POLYGON);
        glVertex2f(-1, 0);
        glVertex2f(1, 0);
        glVertex2f(1, 18);
        glVertex2f(-1, 18);
    glEnd();

    // blade RIGHT
    glBegin(GL_POLYGON);
        glVertex2f(0, -1);
        glVertex2f(18, -1);
        glVertex2f(18, 1);
        glVertex2f(0, 1);
    glEnd();

    // blade DOWN
    glBegin(GL_POLYGON);
        glVertex2f(-1, -18);
        glVertex2f(1, -18);
        glVertex2f(1, 0);
        glVertex2f(-1, 0);
    glEnd();

    // blade LEFT
    glBegin(GL_POLYGON);
        glVertex2f(-18, -1);
        glVertex2f(0, -1);
        glVertex2f(0, 1);
        glVertex2f(-18, 1);
    glEnd();

    glPopMatrix();
}

// plane
void Plane() //
{
    glPushMatrix();

    glTranslatef(planeX,planeY,0);// position of plane use  planeX,planeY,0 to update the plane state

    glScalef(0.7f,0.7f,1);// plane size

    // crash color
    if(isCrash)
        glColor3f(1,0,0);
    else
        glColor3f(0.9,1,0.8);

    glBegin(GL_POLYGON);

        glVertex2f(30,30);
        glVertex2f(30,70);
        glVertex2f(40,50);

    glEnd();

    glBegin(GL_POLYGON);

        glVertex2f(70,0);
        glVertex2f(70,100);
        glVertex2f(90,50);

    glEnd();

    if(isCrash)
        glColor3f(1,0.2f,0.2f);
    else
        glColor3f(1,0.8f,0);

    glBegin(GL_POLYGON);

        glVertex2f(20,50);
        glVertex2f(40,45);
        glVertex2f(80,40);
        glVertex2f(100,40);
        glVertex2f(120,50);
        glVertex2f(100,60);
        glVertex2f(80,60);
        glVertex2f(40,55);

    glEnd();

    if(isCrash)
        glColor3f(1,0,0);
    else
        glColor3f(0.9,1,0.8);

    glBegin(GL_POLYGON);

        glVertex2f(30,30);
        glVertex2f(30,50);
        glVertex2f(40,50);

    glEnd();

    glBegin(GL_POLYGON);

        glVertex2f(70,0);
        glVertex2f(70,50);
        glVertex2f(90,50);

    glEnd();

    glPopMatrix();
}

// background
void background()
{
    if(isNight)
        glColor3f(0.02f,0.02f,0.08f); //black sky
    else
        glColor3f(0.5f,0.8f,1.0f);

    glBegin(GL_POLYGON); //blue sky

        glVertex2f(0,0);
        glVertex2f(300,0);
        glVertex2f(300,220);
        glVertex2f(0,200);

    glEnd();

    if(isNight)
        drawStars();

    if(isJungle)
    {
        drawHills();
    }
    else
    {
        glColor3f(0.0f,0.5f,0.0f); //grass runway

        glBegin(GL_POLYGON);

            glVertex2f(0,0);
            glVertex2f(300,0);
            glVertex2f(300,140);
            glVertex2f(0,140);

        glEnd();

        glColor3f(0.25f,0.25f,0.25f); //runway

        glBegin(GL_POLYGON);

            glVertex2f(0,60);
            glVertex2f(300,60);
            glVertex2f(300,140);
            glVertex2f(0,140);

        glEnd();

        glColor3f(1,1,1);

        for(int i=0;i<300;i+=50) //runway marking
        {
            glBegin(GL_POLYGON);

                glVertex2f(i+10,95);
                glVertex2f(i+30,95);
                glVertex2f(i+30,105);
                glVertex2f(i+10,105);

            glEnd();
        }

    }
}

// keyboard
// keyboard
void keyboard(unsigned char key,int x,int y)//key,X,Y position of mouse click (screen coordinates)
{
    // reset plane
    if(key=='r' || key=='R') //key r to uncrsh and reste the state of the plane
    {
        planeX = -150;
        planeY = 80;
        isCrash = 0;
    }

    if(isCrash) //return not crash state if 0
        return;

    if(key=='w' || key=='W') //press key to go y+5 move plane
        planeY += 5;

    if(key=='s' || key=='S')//press key to go y-5 move pane
        planeY -= 5;

    glutPostRedisplay();
}

// mouse
void mouse(int button,int state,int x,int y) //button and state,X,Y position of mouse click (screen coordinates)
{
    if(button==GLUT_LEFT_BUTTON && state==GLUT_DOWN) //button and state update world
    {
        isJungle = !isJungle;
    }

    if(button==GLUT_RIGHT_BUTTON && state==GLUT_DOWN) //button and state crash and uncrsh plane
    {
        isNight = !isNight;
    }
}

// collision
void checkCrash() //call from update
{
    // windmill position
    float windmillX = 220;
    float windmillY = 95;

    // simple collision box
    if(isJungle)
    {
        if(planeX == 170 &&planeY > 0  && planeY < 60)
        {
            isCrash = 1;//plane is crash
        }
    }
}

// update
void update(int value)
{
    if(!isCrash) //normal movement
    {
        planeX += 1; //plane move 1 step at a time
    }

    for(int i=0;i<6;i++)
    {
        cloudX[i] = cloudX[i] - cloudSpeed; //move the clod x position - cloudSpeed = new position

        if(cloudX[i] < -40)
        {
            cloudX[i] = 340;
        }
    }

    bladeAngle += 5; //rotate blade update using blade angal

    if(bladeAngle > 360) //reste blade
        bladeAngle = 0;

    checkCrash();

    if(planeX > 350)// starts from default
    {
        planeX = -150;
        planeY = 80;

        isNight = !isNight; //make day night

        isCrash = 0;
    }
    // birds movement (only jungle)
    if(!isNight)
    {
    for(int i=0;i<5;i++)
    {
            birdX[i] -= 0.5f;      // fly left
            birdScale[i] -= 0.002f; // shrink

        // reset when off screen or too small
            if(birdX[i] < -50 || birdScale[i] < 0.3f) // if bird position is out of disply or  size is too small
            {
            birdX[i] = 320;
            birdY[i] = 140 + (i * 10);
            birdScale[i] = 1.0f;
            }
        }
    }

    glutPostRedisplay();

    glutTimerFunc(16,update,0);
}

// display
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    background();

    // clouds
    for(int i=0;i<6;i++)
    {
        glPushMatrix();

        glTranslatef(cloudX[i],cloudY[i],0);//6 cloud drow

        Cloud();

        glPopMatrix();
    }

    if(!isNight)
{
    glColor3f(0,0,0);

    for(int i=0;i<5;i++) //create 5 birds
    {
        glPushMatrix();

        glTranslatef(birdX[i], birdY[i], 0); //bird position
        glScalef(birdScale[i], birdScale[i], 1);

        Bird();

        glPopMatrix();
    }
}

    // runway trees
    if(!isJungle)
    {

        for(int i=0;i<=300;i=i+60)
        {
            glPushMatrix();

            glTranslatef(i-200,10,0); //tree position in runway

            Tree();

            glPopMatrix();
        }
    }

    // jungle
    else
    {

        for(int i=0;i<12;i++)
        {
            glPushMatrix();

            glTranslatef(treeX[i],treeY[i],0); //tree position in jungle

            Tree();

            glPopMatrix();
        }

        glPushMatrix();

        glTranslatef(220,20,0); //windmill position

        Windmill();

        glPopMatrix();
    }

    Plane();

    // crash text
    if(isCrash)
    {
        glColor3f(1,0,0);

        glRasterPos2f(110,180);

        char text[] = "PLANE CRASHED!";// storse the plane string

        for(int i=0;text[i]!='\0';i++) // write the plane string
        {
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,text[i]);
        }
    }

    glFlush();
}

// main
int main(int argc,char** argv)
{
    glutInit(&argc,argv);

    glutInitWindowSize(1000,600);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutCreateWindow("Runway");

    init();

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    glutMouseFunc(mouse);

    glutTimerFunc(0,update,0); //int milliseconds,call update, int value input

    glutMainLoop();

    return 0;
}
