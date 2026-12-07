#include "ComplexPlane.h"

#include <algorithm>
#include <cmath>
#include <sstream>
#include <iomanip>

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
    : m_pixelSize(pixelWidth, pixelHeight),
      m_aspectRatio(static_cast<float>(pixelHeight) /
                    static_cast<float>(pixelWidth)),
      m_planeCenter(0.0f, 0.0f),
      m_planeSize(BASE_WIDTH, BASE_HEIGHT * m_aspectRatio),
      m_zoomCount(0),
      m_state(State::CALCULATING),
      m_vArray(sf::Points),
      m_mouseLocation(0.0f, 0.0f)
{
    m_vArray.resize(static_cast<std::size_t>(pixelWidth) *
                    static_cast<std::size_t>(pixelHeight));
}

void ComplexPlane::draw(sf::RenderTarget& target,
                        sf::RenderStates states) const
{
    target.draw(m_vArray, states);
}

void ComplexPlane::updateRender()
{
    if (m_state != State::CALCULATING)
        return;

    const int pixelWidth = m_pixelSize.x;
    const int pixelHeight = m_pixelSize.y;

    for (int i = 0; i < pixelHeight; ++i)
    {
        for (int j = 0; j < pixelWidth; ++j)
        {
            const std::size_t index =
                static_cast<std::size_t>(j) +
                static_cast<std::size_t>(i) * pixelWidth;

            m_vArray[index].position =
                sf::Vector2f(static_cast<float>(j), static_cast<float>(i));

            const sf::Vector2f coord =
                mapPixelToCoords(sf::Vector2i(j, i));

            const std::size_t count = countIterations(coord);

            sf::Uint8 r = 0;
            sf::Uint8 g = 0;
            sf::Uint8 b = 0;
            iterationsToRGB(count, r, g, b);

            m_vArray[index].color = sf::Color(r, g, b);
        }
    }

    m_state = State::DISPLAYING;
}

void ComplexPlane::zoomIn()
{
    ++m_zoomCount;

    const float zoomFactor = std::pow(BASE_ZOOM,
                                      static_cast<float>(m_zoomCount));
    m_planeSize.x = BASE_WIDTH * zoomFactor;
    m_planeSize.y = BASE_HEIGHT * m_aspectRatio * zoomFactor;
    m_state = State::CALCULATING;
}

void ComplexPlane::zoomOut()
{
    --m_zoomCount;

    const float zoomFactor = std::pow(BASE_ZOOM,
                                      static_cast<float>(m_zoomCount));
    m_planeSize.x = BASE_WIDTH * zoomFactor;
    m_planeSize.y = BASE_HEIGHT * m_aspectRatio * zoomFactor;
    m_state = State::CALCULATING;
}

void ComplexPlane::setCenter(sf::Vector2i mousePixel)
{
    m_planeCenter = mapPixelToCoords(mousePixel);
    m_state = State::CALCULATING;
}

void ComplexPlane::setMouseLocation(sf::Vector2i mousePixel)
{
    m_mouseLocation = mapPixelToCoords(mousePixel);
}

void ComplexPlane::loadText(sf::Text& text)
{
    std::ostringstream output;
    output << std::fixed << std::setprecision(6)
           << "Center: (" << m_planeCenter.x << ", "
           << m_planeCenter.y << ")\n"
           << "Cursor: (" << m_mouseLocation.x << ", "
           << m_mouseLocation.y << ")\n"
           << "Zoom: " << m_zoomCount;

    text.setString(output.str());
}

std::size_t ComplexPlane::countIterations(sf::Vector2f coord) const
{
    // Start at z = 0 and repeatedly apply z = z*z + c.
    double real = 0.0;
    double imaginary = 0.0;
    const double cReal = coord.x;
    const double cImaginary = coord.y;

    std::size_t count = 0;

    while (real * real + imaginary * imaginary <= 4.0 &&
           count < MAX_ITER)
    {
        const double nextReal =
            real * real - imaginary * imaginary + cReal;
        const double nextImaginary =
            2.0 * real * imaginary + cImaginary;

        real = nextReal;
        imaginary = nextImaginary;
        ++count;
    }

    return count;
}

void ComplexPlane::iterationsToRGB(std::size_t count,
                                   sf::Uint8& r,
                                   sf::Uint8& g,
                                   sf::Uint8& b) const
{
    if (count >= MAX_ITER)
    {
        r = 0;
        g = 0;
        b = 0;
        return;
    }

    // Five smooth color bands: blue/purple, turquoise, green, yellow, red.
    const float t = static_cast<float>(count) /
                    static_cast<float>(MAX_ITER - 1);

    if (t < 0.20f)
    {
        const float p = t / 0.20f;
        r = static_cast<sf::Uint8>(35 + 75 * p);
        g = static_cast<sf::Uint8>(10 + 35 * p);
        b = static_cast<sf::Uint8>(100 + 155 * p);
    }
    else if (t < 0.40f)
    {
        const float p = (t - 0.20f) / 0.20f;
        r = static_cast<sf::Uint8>(110 - 80 * p);
        g = static_cast<sf::Uint8>(45 + 190 * p);
        b = static_cast<sf::Uint8>(255 - 15 * p);
    }
    else if (t < 0.60f)
    {
        const float p = (t - 0.40f) / 0.20f;
        r = static_cast<sf::Uint8>(30 + 180 * p);
        g = 235;
        b = static_cast<sf::Uint8>(240 - 220 * p);
    }
    else if (t < 0.80f)
    {
        const float p = (t - 0.60f) / 0.20f;
        r = 210;
        g = static_cast<sf::Uint8>(235 - 150 * p);
        b = static_cast<sf::Uint8>(20 - 20 * p);
    }
    else
    {
        const float p = (t - 0.80f) / 0.20f;
        r = 210;
        g = static_cast<sf::Uint8>(85 - 85 * p);
        b = static_cast<sf::Uint8>(0 + 15 * p);
    }
}

sf::Vector2f ComplexPlane::mapPixelToCoords(sf::Vector2i mousePixel) const
{
    const float pixelX = static_cast<float>(mousePixel.x);
    const float pixelY = static_cast<float>(mousePixel.y);

    const float left = m_planeCenter.x - m_planeSize.x / 2.0f;
    const float top = m_planeCenter.y + m_planeSize.y / 2.0f;

    const float real = (pixelX / static_cast<float>(m_pixelSize.x)) *
                       m_planeSize.x + left;

    const float imaginary = top -
        (pixelY / static_cast<float>(m_pixelSize.y)) * m_planeSize.y;

    return sf::Vector2f(real, imaginary);
}
