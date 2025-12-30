#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <string>
#include <cstdint>

#define WIDTH 500
#define HEIGHT 300


struct Point {
    float x;
    float y;

    Point(float x, float y) : x(x), y(y) {}

};


class SoundReader {
    sf::SoundBuffer sb;
    const sf::Int16* samples;
    std::size_t sampleCount;
    unsigned int sampleRate;
    unsigned int channelCount;

public:
    SoundReader(std::string filename) {
        if (!sb.loadFromFile(filename)) {
            throw std::runtime_error("File not found");
        }
        samples = sb.getSamples();
        sampleCount = sb.getSampleCount();
        sampleRate = sb.getSampleRate();
        channelCount = sb.getChannelCount();
    }

    inline const sf::Int16* getSamples() const {
        return samples;
    }

    inline std::size_t getSampleCount() const {
        return sampleCount;
    }

    inline unsigned int getSampleRate() const {
        return sampleRate;
    }

    const sf::SoundBuffer& getSb() const {
        return sb;
    }



};


class Wave {
    constexpr static float AMPLITUDE = 0.003f;
    constexpr static int CENTER_Y = HEIGHT/2;
    SoundReader* sr;
    std::vector<Point> points;
    std::vector<sf::Int16> monoSamples;
    std::size_t currentSample = 0;
    sf::Sound sound;
    sf::VertexArray line;

public:

    Wave(SoundReader* sr) : line(sf::LineStrip, WIDTH) {
        this->sr = sr;
        for (int i = 0; i < WIDTH; i++) {
            points.push_back(Point(i, CENTER_Y));
        }
        for ( std::size_t i = 0; i < this->sr->getSampleCount(); ) {
            monoSamples.push_back(CENTER_Y + AMPLITUDE * this->sr->getSamples()[i]);
            i+=2;
        }
        sound.setBuffer(this->sr->getSb());
        sound.play();

    }

    inline const sf::VertexArray& getLine() const {
        return line;
    }

    void update() {
        addSamples();
        updateLine();
    }

    void addSamples() {
        //float dt = timer->getDeltaTime();
        //unsigned int chunk = this->sr->sampleRate * dt;
        unsigned int chunk = WIDTH;
        float currentSongTime = sound.getPlayingOffset().asSeconds();
        currentSample = (std::size_t)(this->sr->getSampleRate()*currentSongTime);
        std::size_t i = currentSample;
        while (i < currentSample + chunk) {
            short normalizedSample = monoSamples[i];
            std::size_t iOfCurrentSamples = i - currentSample;
            std::size_t iOfScreen = iOfCurrentSamples;
            points[iOfScreen].y = normalizedSample;
            i++;
        }
    }

    void updateLine() {
        for (std::size_t i = 0; i < points.size(); i++) {
            line[i].position = { points[i].x, points[i].y };
            line[i].color = sf::Color::White;
        }
    }

};


class App {
    std::string filename = "Music/podkovanuint16.wav";
    sf::RenderWindow window;
    SoundReader sr;
    Wave wave;

public:
    App() : window(sf::VideoMode(WIDTH, HEIGHT), "Wave"), sr(filename), wave(&sr) {}

    int run() {
        while (window.isOpen())
        {
            sf::Event event;
            while (window.pollEvent(event))
            {
                if (event.type == sf::Event::Closed)
                    window.close();
            }

            window.clear();
            wave.update();
            window.draw(wave.getLine());
            window.display();
        }
        return 0;
    }
};


int main()
{
    App app;
    return app.run();
}
