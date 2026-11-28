#include "pch.h"
#include "CppUnitTest.h"
#include "..\ConsoleApplication2\ConsoleApplication2.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace PartnerTests
{
    TEST_CLASS(RightTrianglePartnerTests)
    {
    public:
        // Позитивный тест: периметр треугольника с катетами 3 и 4
        TEST_METHOD(TestPerimeter_ValidLegs_ReturnsCorrectValue)
        {
            // Arrange
            double a = 3.0;
            double b = 4.0;

            // Act
            double result = RightTriangle::perimeter(a, b);

            // Assert
            Assert::AreEqual(12.0, result, 0.0001);
        }
    };
}
