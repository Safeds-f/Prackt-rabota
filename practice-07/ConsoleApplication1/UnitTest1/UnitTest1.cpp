#include "pch.h"
#include "CppUnitTest.h"
#include "..\ConsoleApplication1\ConsoleApplication1.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace ConsoleApplication1Tests
{
    TEST_CLASS(ConsoleApplication1Tests)
    {
    public:
        // Позитивный тест: сила при корректных массе и ускорении
        TEST_METHOD(TestForce_ValidValues_ReturnsMassTimesAcceleration)
        {
            // Arrange
            double mass = 10.0;
            double acceleration = 2.5;

            // Act
            double result = NewtonLaws ::force(mass, acceleration);

            // Assert
            Assert::AreEqual(25.0, result, 0.0001);
        }

        // Позитивный тест: вес тела при g по умолчанию
        TEST_METHOD(TestWeight_DefaultGravity_ReturnsMassTimesG)
        {
            // Arrange
            double mass = 5.0;

            // Act
            double result = NewtonLaws::weight(mass);

            // Assert
            Assert::AreEqual(49.05, result, 0.0001);
        }

        // Негативный тест: ускорение при нулевой массе
        TEST_METHOD(TestAcceleration_ZeroMass_ThrowsException)
        {
            // Assert (ожидаем исключение при вызове функции)
            Assert::ExpectException<std::invalid_argument>([]()
                {
                    NewtonLaws::acceleration(10.0, 0.0);
                });
        }

        // Негативный тест: масса при нулевом ускорении
        TEST_METHOD(TestMass_ZeroAcceleration_ThrowsException)
        {
            // Assert (ожидаем исключение при вызове функции)
            Assert::ExpectException<std::invalid_argument>([]()
                {
                    NewtonLaws::mass(20.0, 0.0);
                });
        }
    };
}

