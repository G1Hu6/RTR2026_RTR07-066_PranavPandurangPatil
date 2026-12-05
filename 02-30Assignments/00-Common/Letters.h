#pragma once

// header files
#include <windows.h>
#include <gl/GL.h>
#include <math.h>


// variable declarations
// Global Color Arrays
static float shadowDarkColorArr[3] = { 0.45f, 0.0f, 0.0f };
static float bodyLightColorArr[3]  = { 1.0f,  0.0f, 0.0f };

// Static Color Arrays for Indian Tricolor (from Wikipedia)
// Saffron: RGB(255, 153, 51)
// White:   RGB(255, 255, 255)
// Green:   RGB(19, 136, 8)

// Light Shades (Body Faces)
static float saffronLight[3] = { 1.0f, 0.60f, 0.20f };
static float whiteLight[3]   = { 1.0f, 1.0f,  1.0f };
static float greenLight[3]   = { 0.075f, 0.533f, 0.031f };

// Dark Shades (Shadow / 3D Extrusion Faces - 0.45 scale as used earlier)
static float saffronDark[3]  = { 0.45f, 0.27f, 0.09f };
static float whiteDark[3]    = { 0.45f, 0.45f, 0.45f };
static float greenDark[3]    = { 0.034f, 0.240f, 0.014f };

static float gLetterColorAlpha = 1.0f;
static float greyLight[3]  = { 0.60f, 0.60f, 0.60f };
static float greyDark[3]   = { 0.30f, 0.30f, 0.30f };

static inline void glColorLetter3fv(const float* tri, const float* grey)
{
	glColor3f(
		grey[0] + gLetterColorAlpha * (tri[0] - grey[0]),
		grey[1] + gLetterColorAlpha * (tri[1] - grey[1]),
		grey[2] + gLetterColorAlpha * (tri[2] - grey[2])
	);
}


// Color Setter Helper
static inline void setLetterColor(float r, float g, float b)
{
	bodyLightColorArr[0] = r;
	bodyLightColorArr[1] = g;
	bodyLightColorArr[2] = b;
	shadowDarkColorArr[0] = r * 0.45f;
	shadowDarkColorArr[1] = g * 0.45f;
	shadowDarkColorArr[2] = b * 0.45f;
}


// --------------------------------------------------------------------------------------------------------------------
// Letter B
// --------------------------------------------------------------------------------------------------------------------
static inline void drawB(float xPoint, float yPoint)
{
	float height    = 0.40f;
	float width     = 0.24f;
	float stem      = 0.050f;
	float zDepth    = 0.035f;
	float midHeight = height * 0.5f;

	glBegin(GL_QUADS);
	// ======================== Left Vertical Stem ========================
	//------ Upper Half (Orange to White) ------
	// Front Face
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint,        yPoint + midHeight, zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint,        yPoint + height,    zDepth);
	glVertex3f(xPoint + stem, yPoint + height,    zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + stem, yPoint + midHeight, zDepth);

	// Back Face
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xPoint,        yPoint + midHeight, -zDepth);
	glVertex3f(xPoint + stem, yPoint + midHeight, -zDepth);
	glColorLetter3fv(saffronLight, greyLight);
	glVertex3f(xPoint + stem, yPoint + height,    -zDepth);
	glVertex3f(xPoint,        yPoint + height,    -zDepth);

	// Left Face (Outer)
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint, yPoint + midHeight, -zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint, yPoint + height,    -zDepth);
	glVertex3f(xPoint, yPoint + height,     zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint, yPoint + midHeight,  zDepth);

	// Top Face
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint,        yPoint + height,  zDepth);
	glVertex3f(xPoint,        yPoint + height, -zDepth);
	glVertex3f(xPoint + stem, yPoint + height, -zDepth);
	glVertex3f(xPoint + stem, yPoint + height,  zDepth);

	//------ Lower Half (White to Green) ------
	// Front Face
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint,        yPoint,             zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint,        yPoint + midHeight, zDepth);
	glVertex3f(xPoint + stem, yPoint + midHeight, zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + stem, yPoint,             zDepth);

	// Back Face
	glColorLetter3fv(greenLight, greyLight);
	glVertex3f(xPoint,        yPoint,             -zDepth);
	glVertex3f(xPoint + stem, yPoint,             -zDepth);
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xPoint + stem, yPoint + midHeight, -zDepth);
	glVertex3f(xPoint,        yPoint + midHeight, -zDepth);

	// Left Face (Outer)
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint, yPoint,             -zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint, yPoint + midHeight, -zDepth);
	glVertex3f(xPoint, yPoint + midHeight,  zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint, yPoint,              zDepth);

	// Bottom Face
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint,        yPoint,  zDepth);
	glVertex3f(xPoint + stem, yPoint,  zDepth);
	glVertex3f(xPoint + stem, yPoint, -zDepth);
	glVertex3f(xPoint,        yPoint, -zDepth);

	// ======================== Top Horizontal Bar (Saffron) ========================
	// Front Face
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint + height - stem,  zDepth);
	glVertex3f(xPoint + stem,  yPoint + height,         zDepth);
	glVertex3f(xPoint + width, yPoint + height,         zDepth);
	glVertex3f(xPoint + width, yPoint + height - stem,  zDepth);

	// Back Face
	glColorLetter3fv(saffronLight, greyLight);
	glVertex3f(xPoint + stem,  yPoint + height - stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + height - stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + height,        -zDepth);
	glVertex3f(xPoint + stem,  yPoint + height,        -zDepth);

	// Top Face
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint + height,  zDepth);
	glVertex3f(xPoint + stem,  yPoint + height, -zDepth);
	glVertex3f(xPoint + width, yPoint + height, -zDepth);
	glVertex3f(xPoint + width, yPoint + height,  zDepth);

	// Bottom Face (Inner)
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint + height - stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + height - stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + height - stem, -zDepth);
	glVertex3f(xPoint + stem,  yPoint + height - stem, -zDepth);

	// ======================== Middle Horizontal Bar (White) ========================
	// Front Face
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint + midHeight - 0.5f * stem,  zDepth);
	glVertex3f(xPoint + stem,  yPoint + midHeight + 0.5f * stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight + 0.5f * stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight - 0.5f * stem,  zDepth);

	// Back Face
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xPoint + stem,  yPoint + midHeight - 0.5f * stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight - 0.5f * stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight + 0.5f * stem, -zDepth);
	glVertex3f(xPoint + stem,  yPoint + midHeight + 0.5f * stem, -zDepth);

	// Top Face
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint + midHeight + 0.5f * stem,  zDepth);
	glVertex3f(xPoint + stem,  yPoint + midHeight + 0.5f * stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight + 0.5f * stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight + 0.5f * stem,  zDepth);

	// Bottom Face
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint + midHeight - 0.5f * stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight - 0.5f * stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight - 0.5f * stem, -zDepth);
	glVertex3f(xPoint + stem,  yPoint + midHeight - 0.5f * stem, -zDepth);

	// ======================== Bottom Horizontal Bar (Green) ========================
	// Front Face
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint,         zDepth);
	glVertex3f(xPoint + stem,  yPoint + stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + stem,  zDepth);
	glVertex3f(xPoint + width, yPoint,         zDepth);

	// Back Face
	glColorLetter3fv(greenLight, greyLight);
	glVertex3f(xPoint + stem,  yPoint,        -zDepth);
	glVertex3f(xPoint + width, yPoint,        -zDepth);
	glVertex3f(xPoint + width, yPoint + stem, -zDepth);
	glVertex3f(xPoint + stem,  yPoint + stem, -zDepth);

	// Bottom Face
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint,  zDepth);
	glVertex3f(xPoint + width, yPoint,  zDepth);
	glVertex3f(xPoint + width, yPoint, -zDepth);
	glVertex3f(xPoint + stem,  yPoint, -zDepth);

	// Top Face (Inner)
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint + stem,  zDepth);
	glVertex3f(xPoint + stem,  yPoint + stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + stem,  zDepth);

	// ======================== Upper Right Vertical Segment (Orange to White) ========================
	// Front Face
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + midHeight, zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + height,    zDepth);
	glVertex3f(xPoint + width,        yPoint + height,    zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width,        yPoint + midHeight, zDepth);

	// Back Face
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xPoint + width - stem, yPoint + midHeight, -zDepth);
	glVertex3f(xPoint + width,        yPoint + midHeight, -zDepth);
	glColorLetter3fv(saffronLight, greyLight);
	glVertex3f(xPoint + width,        yPoint + height,    -zDepth);
	glVertex3f(xPoint + width - stem, yPoint + height,    -zDepth);

	// Right Face (Outer)
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width, yPoint + midHeight,  zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + width, yPoint + height,     zDepth);
	glVertex3f(xPoint + width, yPoint + height,    -zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width, yPoint + midHeight, -zDepth);

	// Left Face (Inner)
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + midHeight, -zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + height,    -zDepth);
	glVertex3f(xPoint + width - stem, yPoint + height,     zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + midHeight,  zDepth);

	// ======================== Lower Right Vertical Segment (White to Green) ========================
	// Front Face
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint,             zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + midHeight, zDepth);
	glVertex3f(xPoint + width,        yPoint + midHeight, zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + width,        yPoint,             zDepth);

	// Back Face
	glColorLetter3fv(greenLight, greyLight);
	glVertex3f(xPoint + width - stem, yPoint,             -zDepth);
	glVertex3f(xPoint + width,        yPoint,             -zDepth);
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xPoint + width,        yPoint + midHeight, -zDepth);
	glVertex3f(xPoint + width - stem, yPoint + midHeight, -zDepth);

	// Right Face (Outer)
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + width, yPoint,              zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width, yPoint + midHeight,  zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight, -zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + width, yPoint,             -zDepth);

	// Left Face (Inner)
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint,             -zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + midHeight, -zDepth);
	glVertex3f(xPoint + width - stem, yPoint + midHeight,  zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint,              zDepth);
	glEnd();
}


// --------------------------------------------------------------------------------------------------------------------
// Letter H
// --------------------------------------------------------------------------------------------------------------------
static inline void drawH(float xPoint, float yPoint)
{
	float height    = 0.40f;
	float width     = 0.24f;
	float stem      = 0.050f;
	float zDepth    = 0.035f;
	float midHeight = height * 0.5f;

	glBegin(GL_QUADS);
	// ======================== Left Vertical Stem ========================
	//------ Upper Half (Orange to White) ------
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint,        yPoint + midHeight, zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint,        yPoint + height,    zDepth);
	glVertex3f(xPoint + stem, yPoint + height,    zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + stem, yPoint + midHeight, zDepth);

	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xPoint,        yPoint + midHeight, -zDepth);
	glVertex3f(xPoint + stem, yPoint + midHeight, -zDepth);
	glColorLetter3fv(saffronLight, greyLight);
	glVertex3f(xPoint + stem, yPoint + height,    -zDepth);
	glVertex3f(xPoint,        yPoint + height,    -zDepth);

	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint, yPoint + midHeight, -zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint, yPoint + height,    -zDepth);
	glVertex3f(xPoint, yPoint + height,     zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint, yPoint + midHeight,  zDepth);

	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint,        yPoint + height,  zDepth);
	glVertex3f(xPoint,        yPoint + height, -zDepth);
	glVertex3f(xPoint + stem, yPoint + height, -zDepth);
	glVertex3f(xPoint + stem, yPoint + height,  zDepth);

	//------ Lower Half (White to Green) ------
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint,        yPoint,             zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint,        yPoint + midHeight, zDepth);
	glVertex3f(xPoint + stem, yPoint + midHeight, zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + stem, yPoint,             zDepth);

	glColorLetter3fv(greenLight, greyLight);
	glVertex3f(xPoint,        yPoint,             -zDepth);
	glVertex3f(xPoint + stem, yPoint,             -zDepth);
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xPoint + stem, yPoint + midHeight, -zDepth);
	glVertex3f(xPoint,        yPoint + midHeight, -zDepth);

	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint, yPoint,             -zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint, yPoint + midHeight, -zDepth);
	glVertex3f(xPoint, yPoint + midHeight,  zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint, yPoint,              zDepth);

	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint,        yPoint,  zDepth);
	glVertex3f(xPoint + stem, yPoint,  zDepth);
	glVertex3f(xPoint + stem, yPoint, -zDepth);
	glVertex3f(xPoint,        yPoint, -zDepth);

	// ======================== Right Vertical Stem ========================
	//------ Upper Half (Orange to White) ------
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + midHeight, zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + height,    zDepth);
	glVertex3f(xPoint + width,        yPoint + height,    zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width,        yPoint + midHeight, zDepth);

	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xPoint + width - stem, yPoint + midHeight, -zDepth);
	glVertex3f(xPoint + width,        yPoint + midHeight, -zDepth);
	glColorLetter3fv(saffronLight, greyLight);
	glVertex3f(xPoint + width,        yPoint + height,    -zDepth);
	glVertex3f(xPoint + width - stem, yPoint + height,    -zDepth);

	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width, yPoint + midHeight,  zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + width, yPoint + height,     zDepth);
	glVertex3f(xPoint + width, yPoint + height,    -zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width, yPoint + midHeight, -zDepth);

	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + height,  zDepth);
	glVertex3f(xPoint + width - stem, yPoint + height, -zDepth);
	glVertex3f(xPoint + width,        yPoint + height, -zDepth);
	glVertex3f(xPoint + width,        yPoint + height,  zDepth);

	//------ Lower Half (White to Green) ------
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint,             zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + midHeight, zDepth);
	glVertex3f(xPoint + width,        yPoint + midHeight, zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + width,        yPoint,             zDepth);

	glColorLetter3fv(greenLight, greyLight);
	glVertex3f(xPoint + width - stem, yPoint,             -zDepth);
	glVertex3f(xPoint + width,        yPoint,             -zDepth);
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xPoint + width,        yPoint + midHeight, -zDepth);
	glVertex3f(xPoint + width - stem, yPoint + midHeight, -zDepth);

	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + width, yPoint,              zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width, yPoint + midHeight,  zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight, -zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + width, yPoint,             -zDepth);

	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint,  zDepth);
	glVertex3f(xPoint + width,        yPoint,  zDepth);
	glVertex3f(xPoint + width,        yPoint, -zDepth);
	glVertex3f(xPoint + width - stem, yPoint, -zDepth);

	// ======================== Middle Horizontal Crossbar (White) ========================
	// Front Face
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + stem,          yPoint + midHeight - 0.5f * stem,  zDepth);
	glVertex3f(xPoint + stem,          yPoint + midHeight + 0.5f * stem,  zDepth);
	glVertex3f(xPoint + width - stem,  yPoint + midHeight + 0.5f * stem,  zDepth);
	glVertex3f(xPoint + width - stem,  yPoint + midHeight - 0.5f * stem,  zDepth);

	// Back Face
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xPoint + stem,          yPoint + midHeight - 0.5f * stem, -zDepth);
	glVertex3f(xPoint + width - stem,  yPoint + midHeight - 0.5f * stem, -zDepth);
	glVertex3f(xPoint + width - stem,  yPoint + midHeight + 0.5f * stem, -zDepth);
	glVertex3f(xPoint + stem,          yPoint + midHeight + 0.5f * stem, -zDepth);

	// Top Face
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + stem,          yPoint + midHeight + 0.5f * stem,  zDepth);
	glVertex3f(xPoint + stem,          yPoint + midHeight + 0.5f * stem, -zDepth);
	glVertex3f(xPoint + width - stem,  yPoint + midHeight + 0.5f * stem, -zDepth);
	glVertex3f(xPoint + width - stem,  yPoint + midHeight + 0.5f * stem,  zDepth);

	// Bottom Face
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + stem,          yPoint + midHeight - 0.5f * stem,  zDepth);
	glVertex3f(xPoint + width - stem,  yPoint + midHeight - 0.5f * stem,  zDepth);
	glVertex3f(xPoint + width - stem,  yPoint + midHeight - 0.5f * stem, -zDepth);
	glVertex3f(xPoint + stem,          yPoint + midHeight - 0.5f * stem, -zDepth);
	glEnd();
}


// --------------------------------------------------------------------------------------------------------------------
// Letter A
// --------------------------------------------------------------------------------------------------------------------
static inline void drawA(float xPoint, float yPoint)
{
	float height    = 0.40f;
	float slant     = 0.10f;
	float width     = 0.050f;
	float zDepth    = 0.035f;
	float midHeight = height * 0.5f;
	float midSlant  = slant * 0.5f;

	float xApex       = xPoint + slant;
	float dW          = 0.040f;
	float dH          = midHeight - (0.5f * dW);
	float leftCrossX  = xApex - midSlant + width - 0.008f;
	float rightCrossX = xApex + midSlant + 0.008f;

	glBegin(GL_QUADS);
	// ======================== Left Leg ('/') ========================
	//------ Front Face -------
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex - midSlant,         yPoint + midHeight, zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xApex,                    yPoint + height,    zDepth);
	glVertex3f(xApex + width,            yPoint + height,    zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex - midSlant + width, yPoint + midHeight, zDepth);

	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xApex - slant,            yPoint,             zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex - midSlant,         yPoint + midHeight, zDepth);
	glVertex3f(xApex - midSlant + width, yPoint + midHeight, zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xApex - slant + width,    yPoint,             zDepth);

	//------ Left Face (Outer) -------
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex - midSlant, yPoint + midHeight, -zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xApex,            yPoint + height,    -zDepth);
	glVertex3f(xApex,            yPoint + height,     zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex - midSlant, yPoint + midHeight,  zDepth);

	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xApex - slant,    yPoint,             -zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex - midSlant, yPoint + midHeight, -zDepth);
	glVertex3f(xApex - midSlant, yPoint + midHeight,  zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xApex - slant,    yPoint,              zDepth);

	//------ Top Face -------
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xApex,         yPoint + height,  zDepth);
	glVertex3f(xApex,         yPoint + height, -zDepth);
	glVertex3f(xApex + width, yPoint + height, -zDepth);
	glVertex3f(xApex + width, yPoint + height,  zDepth);

	//------ Right Face (Inner) -----
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex - midSlant + width, yPoint + midHeight,  zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xApex + width,            yPoint + height,     zDepth);
	glVertex3f(xApex + width,            yPoint + height,    -zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex - midSlant + width, yPoint + midHeight, -zDepth);

	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xApex - slant + width,    yPoint,              zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex - midSlant + width, yPoint + midHeight,  zDepth);
	glVertex3f(xApex - midSlant + width, yPoint + midHeight, -zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xApex - slant + width,    yPoint,             -zDepth);

	//------ Bottom Face -----
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xApex - slant,         yPoint,  zDepth);
	glVertex3f(xApex - slant,         yPoint, -zDepth);
	glVertex3f(xApex - slant + width, yPoint, -zDepth);
	glVertex3f(xApex - slant + width, yPoint,  zDepth);

	//------ Back Face -------
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xApex - midSlant,         yPoint + midHeight, -zDepth);
	glColorLetter3fv(saffronLight, greyLight);
	glVertex3f(xApex,                    yPoint + height,    -zDepth);
	glVertex3f(xApex + width,            yPoint + height,    -zDepth);
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xApex - midSlant + width, yPoint + midHeight, -zDepth);

	glColorLetter3fv(greenLight, greyLight);
	glVertex3f(xApex - slant,            yPoint,             -zDepth);
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xApex - midSlant,         yPoint + midHeight, -zDepth);
	glVertex3f(xApex - midSlant + width, yPoint + midHeight, -zDepth);
	glColorLetter3fv(greenLight, greyLight);
	glVertex3f(xApex - slant + width,    yPoint,             -zDepth);

	// ======================== Right Leg ('\') ========================
	//------ Front Face -------
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xApex,                    yPoint + height,    zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex + midSlant,         yPoint + midHeight, zDepth);
	glVertex3f(xApex + midSlant + width, yPoint + midHeight, zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xApex + width,            yPoint + height,    zDepth);

	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex + midSlant,         yPoint + midHeight, zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xApex + slant,             yPoint,             zDepth);
	glVertex3f(xApex + slant + width,     yPoint,             zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex + midSlant + width, yPoint + midHeight, zDepth);

	//------ Right Face (Outer) -------
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex + midSlant + width, yPoint + midHeight,  zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xApex + width,            yPoint + height,     zDepth);
	glVertex3f(xApex + width,            yPoint + height,    -zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex + midSlant + width, yPoint + midHeight, -zDepth);

	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xApex + slant + width,     yPoint,              zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex + midSlant + width, yPoint + midHeight,  zDepth);
	glVertex3f(xApex + midSlant + width, yPoint + midHeight, -zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xApex + slant + width,     yPoint,             -zDepth);

	//------ Left Face (Inner) -------
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex + midSlant, yPoint + midHeight, -zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xApex,            yPoint + height,    -zDepth);
	glVertex3f(xApex,            yPoint + height,     zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex + midSlant, yPoint + midHeight,  zDepth);

	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xApex + slant,    yPoint,             -zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xApex + midSlant, yPoint + midHeight, -zDepth);
	glVertex3f(xApex + midSlant, yPoint + midHeight,  zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xApex + slant,    yPoint,              zDepth);

	//------ Top Face -------
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xApex,         yPoint + height,  zDepth);
	glVertex3f(xApex,         yPoint + height, -zDepth);
	glVertex3f(xApex + width, yPoint + height, -zDepth);
	glVertex3f(xApex + width, yPoint + height,  zDepth);

	//------ Bottom Face -------
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xApex + slant,         yPoint,  zDepth);
	glVertex3f(xApex + slant,         yPoint, -zDepth);
	glVertex3f(xApex + slant + width, yPoint, -zDepth);
	glVertex3f(xApex + slant + width, yPoint,  zDepth);

	//------ Back Face -------
	glColorLetter3fv(saffronLight, greyLight);
	glVertex3f(xApex,                    yPoint + height,    -zDepth);
	glVertex3f(xApex + width,            yPoint + height,    -zDepth);
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xApex + midSlant + width, yPoint + midHeight, -zDepth);
	glVertex3f(xApex + midSlant,         yPoint + midHeight, -zDepth);

	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xApex + midSlant,         yPoint + midHeight, -zDepth);
	glVertex3f(xApex + midSlant + width, yPoint + midHeight, -zDepth);
	glColorLetter3fv(greenLight, greyLight);
	glVertex3f(xApex + slant + width,     yPoint,             -zDepth);
	glVertex3f(xApex + slant,             yPoint,             -zDepth);

	// ======================== Crossbar ('-') ========================
	//------ Front Face -------
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(leftCrossX,  yPoint + dH,      zDepth);
	glVertex3f(leftCrossX,  yPoint + dH + dW, zDepth);
	glVertex3f(rightCrossX, yPoint + dH + dW, zDepth);
	glVertex3f(rightCrossX, yPoint + dH,      zDepth);

	//------ Back Face -------
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(leftCrossX,  yPoint + dH,      -zDepth);
	glVertex3f(rightCrossX, yPoint + dH,      -zDepth);
	glVertex3f(rightCrossX, yPoint + dH + dW, -zDepth);
	glVertex3f(leftCrossX,  yPoint + dH + dW, -zDepth);

	//------ Top Face -------
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(leftCrossX,  yPoint + dH + dW,  zDepth);
	glVertex3f(leftCrossX,  yPoint + dH + dW, -zDepth);
	glVertex3f(rightCrossX, yPoint + dH + dW, -zDepth);
	glVertex3f(rightCrossX, yPoint + dH + dW,  zDepth);

	//------ Bottom Face -------
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(leftCrossX,  yPoint + dH,  zDepth);
	glVertex3f(rightCrossX, yPoint + dH,  zDepth);
	glVertex3f(rightCrossX, yPoint + dH, -zDepth);
	glVertex3f(leftCrossX,  yPoint + dH, -zDepth);
	glEnd();
}


// --------------------------------------------------------------------------------------------------------------------
// Letter R
// --------------------------------------------------------------------------------------------------------------------
static inline void drawR(float xPoint, float yPoint)
{
	float height    = 0.40f;
	float width     = 0.24f;
	float stem      = 0.050f;
	float zDepth    = 0.035f;
	float midHeight = height * 0.5f;

	glBegin(GL_QUADS);
	// ======================== Left Vertical Stem ========================
	//------ Upper Half (Orange to White) ------
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint,        yPoint + midHeight, zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint,        yPoint + height,    zDepth);
	glVertex3f(xPoint + stem, yPoint + height,    zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + stem, yPoint + midHeight, zDepth);

	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xPoint,        yPoint + midHeight, -zDepth);
	glVertex3f(xPoint + stem, yPoint + midHeight, -zDepth);
	glColorLetter3fv(saffronLight, greyLight);
	glVertex3f(xPoint + stem, yPoint + height,    -zDepth);
	glVertex3f(xPoint,        yPoint + height,    -zDepth);

	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint, yPoint + midHeight, -zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint, yPoint + height,    -zDepth);
	glVertex3f(xPoint, yPoint + height,     zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint, yPoint + midHeight,  zDepth);

	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint,        yPoint + height,  zDepth);
	glVertex3f(xPoint,        yPoint + height, -zDepth);
	glVertex3f(xPoint + stem, yPoint + height, -zDepth);
	glVertex3f(xPoint + stem, yPoint + height,  zDepth);

	//------ Lower Half (White to Green) ------
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint,        yPoint,             zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint,        yPoint + midHeight, zDepth);
	glVertex3f(xPoint + stem, yPoint + midHeight, zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint + stem, yPoint,             zDepth);

	glColorLetter3fv(greenLight, greyLight);
	glVertex3f(xPoint,        yPoint,             -zDepth);
	glVertex3f(xPoint + stem, yPoint,             -zDepth);
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xPoint + stem, yPoint + midHeight, -zDepth);
	glVertex3f(xPoint,        yPoint + midHeight, -zDepth);

	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint, yPoint,             -zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint, yPoint + midHeight, -zDepth);
	glVertex3f(xPoint, yPoint + midHeight,  zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint, yPoint,              zDepth);

	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(xPoint,        yPoint,  zDepth);
	glVertex3f(xPoint + stem, yPoint,  zDepth);
	glVertex3f(xPoint + stem, yPoint, -zDepth);
	glVertex3f(xPoint,        yPoint, -zDepth);

	// ======================== Top Horizontal Bar (Saffron) ========================
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint + height - stem,  zDepth);
	glVertex3f(xPoint + stem,  yPoint + height,         zDepth);
	glVertex3f(xPoint + width, yPoint + height,         zDepth);
	glVertex3f(xPoint + width, yPoint + height - stem,  zDepth);

	glColorLetter3fv(saffronLight, greyLight);
	glVertex3f(xPoint + stem,  yPoint + height - stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + height - stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + height,        -zDepth);
	glVertex3f(xPoint + stem,  yPoint + height,        -zDepth);

	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint + height,  zDepth);
	glVertex3f(xPoint + stem,  yPoint + height, -zDepth);
	glVertex3f(xPoint + width, yPoint + height, -zDepth);
	glVertex3f(xPoint + width, yPoint + height,  zDepth);

	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint + height - stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + height - stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + height - stem, -zDepth);
	glVertex3f(xPoint + stem,  yPoint + height - stem, -zDepth);

	// ======================== Middle Horizontal Bar (White) ========================
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint + midHeight - 0.5f * stem,  zDepth);
	glVertex3f(xPoint + stem,  yPoint + midHeight + 0.5f * stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight + 0.5f * stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight - 0.5f * stem,  zDepth);

	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xPoint + stem,  yPoint + midHeight - 0.5f * stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight - 0.5f * stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight + 0.5f * stem, -zDepth);
	glVertex3f(xPoint + stem,  yPoint + midHeight + 0.5f * stem, -zDepth);

	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint + midHeight + 0.5f * stem,  zDepth);
	glVertex3f(xPoint + stem,  yPoint + midHeight + 0.5f * stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight + 0.5f * stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight + 0.5f * stem,  zDepth);

	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + stem,  yPoint + midHeight - 0.5f * stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight - 0.5f * stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + midHeight - 0.5f * stem, -zDepth);
	glVertex3f(xPoint + stem,  yPoint + midHeight - 0.5f * stem, -zDepth);

	// ======================== Upper Right Vertical Segment (Orange to White) ========================
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + midHeight, zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + height,    zDepth);
	glVertex3f(xPoint + width,        yPoint + height,    zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width,        yPoint + midHeight, zDepth);

	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(xPoint + width - stem, yPoint + midHeight, -zDepth);
	glVertex3f(xPoint + width,        yPoint + midHeight, -zDepth);
	glColorLetter3fv(saffronLight, greyLight);
	glVertex3f(xPoint + width,        yPoint + height,    -zDepth);
	glVertex3f(xPoint + width - stem, yPoint + height,    -zDepth);

	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width, yPoint + midHeight,  zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + width, yPoint + height,     zDepth);
	glVertex3f(xPoint + width, yPoint + height,    -zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width, yPoint + midHeight, -zDepth);

	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + midHeight, -zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + height,    -zDepth);
	glVertex3f(xPoint + width - stem, yPoint + height,     zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(xPoint + width - stem, yPoint + midHeight,  zDepth);

	// ======================== Lower Slanted Leg (White to Green) ========================
	float legTopX1 = xPoint + width - 1.8f * stem;
	float legTopX2 = legTopX1 + stem;
	float legBotX1 = xPoint + width - stem;
	float legBotX2 = xPoint + width;

	// Front Face
	glColorLetter3fv(greenDark, greyDark); glVertex3f(legBotX1, yPoint,             zDepth);
	glColorLetter3fv(whiteDark, greyDark); glVertex3f(legTopX1, yPoint + midHeight, zDepth);
	                       glVertex3f(legTopX2, yPoint + midHeight, zDepth);
	glColorLetter3fv(greenDark, greyDark); glVertex3f(legBotX2, yPoint,             zDepth);

	// Back Face
	glColorLetter3fv(greenLight, greyLight); glVertex3f(legBotX1, yPoint,             -zDepth);
	                        glVertex3f(legBotX2, yPoint,             -zDepth);
	glColorLetter3fv(whiteLight, greyLight); glVertex3f(legTopX2, yPoint + midHeight, -zDepth);
	                        glVertex3f(legTopX1, yPoint + midHeight, -zDepth);

	// Left Face
	glColorLetter3fv(greenDark, greyDark); glVertex3f(legBotX1, yPoint,             -zDepth);
	glColorLetter3fv(whiteDark, greyDark); glVertex3f(legTopX1, yPoint + midHeight, -zDepth);
	                       glVertex3f(legTopX1, yPoint + midHeight,  zDepth);
	glColorLetter3fv(greenDark, greyDark); glVertex3f(legBotX1, yPoint,              zDepth);

	// Right Face
	glColorLetter3fv(greenDark, greyDark); glVertex3f(legBotX2, yPoint,              zDepth);
	glColorLetter3fv(whiteDark, greyDark); glVertex3f(legTopX2, yPoint + midHeight,  zDepth);
	                       glVertex3f(legTopX2, yPoint + midHeight, -zDepth);
	glColorLetter3fv(greenDark, greyDark); glVertex3f(legBotX2, yPoint,             -zDepth);

	// Bottom Face
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(legBotX1, yPoint,  zDepth);
	glVertex3f(legBotX2, yPoint,  zDepth);
	glVertex3f(legBotX2, yPoint, -zDepth);
	glVertex3f(legBotX1, yPoint, -zDepth);
	glEnd();
}


// --------------------------------------------------------------------------------------------------------------------
// Letter T
// --------------------------------------------------------------------------------------------------------------------
static inline void drawT(float xPoint, float yPoint)
{
	float height    = 0.40f;
	float width     = 0.24f;
	float stem      = 0.050f;
	float zDepth    = 0.035f;
	float midHeight = height * 0.5f;
	float stemX     = xPoint + (width - stem) * 0.5f;

	glBegin(GL_QUADS);
	// ======================== Top Horizontal Bar (Saffron) ========================
	// Front Face
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint,         yPoint + height - stem,  zDepth);
	glVertex3f(xPoint,         yPoint + height,         zDepth);
	glVertex3f(xPoint + width, yPoint + height,         zDepth);
	glVertex3f(xPoint + width, yPoint + height - stem,  zDepth);

	// Back Face
	glColorLetter3fv(saffronLight, greyLight);
	glVertex3f(xPoint,         yPoint + height - stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + height - stem, -zDepth);
	glVertex3f(xPoint + width, yPoint + height,        -zDepth);
	glVertex3f(xPoint,         yPoint + height,        -zDepth);

	// Left Face
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint, yPoint + height - stem, -zDepth);
	glVertex3f(xPoint, yPoint + height,        -zDepth);
	glVertex3f(xPoint, yPoint + height,         zDepth);
	glVertex3f(xPoint, yPoint + height - stem,  zDepth);

	// Right Face
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint + width, yPoint + height - stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + height,         zDepth);
	glVertex3f(xPoint + width, yPoint + height,        -zDepth);
	glVertex3f(xPoint + width, yPoint + height - stem, -zDepth);

	// Top Face
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint,         yPoint + height,  zDepth);
	glVertex3f(xPoint,         yPoint + height, -zDepth);
	glVertex3f(xPoint + width, yPoint + height, -zDepth);
	glVertex3f(xPoint + width, yPoint + height,  zDepth);

	// Bottom Face
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(xPoint,         yPoint + height - stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + height - stem,  zDepth);
	glVertex3f(xPoint + width, yPoint + height - stem, -zDepth);
	glVertex3f(xPoint,         yPoint + height - stem, -zDepth);

	// ======================== Central Vertical Stem ========================
	//------ Upper Half (Orange to White) ------
	// Front Face
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(stemX,        yPoint + midHeight,     zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(stemX,        yPoint + height - stem, zDepth);
	glVertex3f(stemX + stem, yPoint + height - stem, zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(stemX + stem, yPoint + midHeight,     zDepth);

	// Back Face
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(stemX,        yPoint + midHeight,     -zDepth);
	glVertex3f(stemX + stem, yPoint + midHeight,     -zDepth);
	glColorLetter3fv(saffronLight, greyLight);
	glVertex3f(stemX + stem, yPoint + height - stem, -zDepth);
	glVertex3f(stemX,        yPoint + height - stem, -zDepth);

	// Left Face
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(stemX, yPoint + midHeight,     -zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(stemX, yPoint + height - stem, -zDepth);
	glVertex3f(stemX, yPoint + height - stem,  zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(stemX, yPoint + midHeight,      zDepth);

	// Right Face
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(stemX + stem, yPoint + midHeight,      zDepth);
	glColorLetter3fv(saffronDark, greyDark);
	glVertex3f(stemX + stem, yPoint + height - stem,  zDepth);
	glVertex3f(stemX + stem, yPoint + height - stem, -zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(stemX + stem, yPoint + midHeight,     -zDepth);

	//------ Lower Half (White to Green) ------
	// Front Face
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(stemX,        yPoint,             zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(stemX,        yPoint + midHeight, zDepth);
	glVertex3f(stemX + stem, yPoint + midHeight, zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(stemX + stem, yPoint,             zDepth);

	// Back Face
	glColorLetter3fv(greenLight, greyLight);
	glVertex3f(stemX,        yPoint,             -zDepth);
	glVertex3f(stemX + stem, yPoint,             -zDepth);
	glColorLetter3fv(whiteLight, greyLight);
	glVertex3f(stemX + stem, yPoint + midHeight, -zDepth);
	glVertex3f(stemX,        yPoint + midHeight, -zDepth);

	// Left Face
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(stemX, yPoint,             -zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(stemX, yPoint + midHeight, -zDepth);
	glVertex3f(stemX, yPoint + midHeight,  zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(stemX, yPoint,              zDepth);

	// Right Face
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(stemX + stem, yPoint,              zDepth);
	glColorLetter3fv(whiteDark, greyDark);
	glVertex3f(stemX + stem, yPoint + midHeight,  zDepth);
	glVertex3f(stemX + stem, yPoint + midHeight, -zDepth);
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(stemX + stem, yPoint,             -zDepth);

	// Bottom Face
	glColorLetter3fv(greenDark, greyDark);
	glVertex3f(stemX,        yPoint,  zDepth);
	glVertex3f(stemX + stem, yPoint,  zDepth);
	glVertex3f(stemX + stem, yPoint, -zDepth);
	glVertex3f(stemX,        yPoint, -zDepth);
	glEnd();
}
