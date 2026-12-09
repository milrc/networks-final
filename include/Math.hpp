#pragma once
#include <iostream>
#include <cmath>
#include <string>

struct Point;

struct Vector2 {
    float x;
    float y;

    //constructors
    Vector2(float _x, float _y);
    Vector2(const Vector2&);
    Vector2(Point point);
    Vector2(std::string string);
    Vector2();

    //Helper Functions
    float Dot(Vector2 Other);
    float AngleTo(Vector2 Other);
    Vector2 Project(Vector2 On);
    static Vector2 Lerp(Vector2 From, Vector2 To, float T){return From + (To - From) * T;};
    Vector2& Lerp(Vector2 To, float T);
    float Magnitude();
    float Length();
    Vector2 Normalized();
    float DistanceTo(Vector2 target) const;
    Vector2 DirectionTo(Vector2 target) const;
    Vector2& MoveTowards(Vector2 target, float delta);
    bool Equals(Vector2 other);
    std::string ToString();
    static Vector2 FromString(std::string);
    Vector2 Rotate(float byRadians);

    //Operator overrides
    Vector2 operator*(const Vector2& other) const;
    Vector2 operator*(const float& other) const;
    Vector2 operator/(const Vector2& other) const;
    Vector2 operator/(const float& other) const;
    Vector2 operator+(const Vector2& other) const;
    Vector2 operator-(const Vector2& other) const;
    Vector2 operator-() const;
    Vector2& operator*=(const Vector2& other);
    Vector2& operator*=(const float& other);
    Vector2& operator/=(const Vector2& other);
    Vector2& operator/=(const float& other);
    Vector2& operator+=(const Vector2& other);
    Vector2& operator-=(const Vector2& other);
    bool operator==(const Vector2& other);
    bool operator!=(const Vector2& other);

    friend std::ostream& operator<<(std::ostream& os, const Vector2& vect);
};

struct Point {
    int x;
    int y;
    Point(int _x, int _y);
    Point(const Point&);
    Point(Vector2 vector);
    Point();

    Point SnapToInterval(int intervalLength);
    Point DirectionTo(Point target) const;
    bool Equals(Point other);
    std::string ToString();

    //Operator overrides
    Point operator*(const Point& other) const;
    Point operator*(const int& other) const;
    Point operator/(const Point& other) const;
    Point operator/(const int& other) const;
    Point operator+(const Point& other) const;
    Point operator-(const Point& other) const;
    Point operator-() const;
    Point& operator*=(const Point& other);
    Point& operator*=(const int& other);
    Point& operator/=(const Point& other);
    Point& operator/=(const int& other);
    Point& operator+=(const Point& other);
    Point& operator-=(const Point& other);
    bool operator==(const Point& other);
    bool operator!=(const Point& other);

    friend std::ostream& operator<<(std::ostream& os, const Point& point);
};

float MoveTowards(float from, float to, float delta);
