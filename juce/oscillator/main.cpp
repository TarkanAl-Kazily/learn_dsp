#include <juce_core/juce_core.h>
#include <JuceHeader.h>

#include <iostream>


class MainContentComponent : AudioSource {

    MainContentComponent();
    virtual ~MainContentComponent() override;

    virtual void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;

    virtual void releaseResources() override;

    virtual void getNextAudioBlock(const AudioSourceChannelInfo &bufferToFill) override;

};

int main (int argc, char* argv[])
{

    std::cout << "Hello world" << std::endl;

    AudioDeviceManager manager;

    std::cout << "Initializing..." << std::endl;
    std::cout << manager.initialiseWithDefaultDevices(0, 2) << std::endl;

    for (int i = 0; i < 10; i++) {
        manager.playTestSound();
    }

    // Your code goes here!
    ignoreUnused(argc, argv);

    return 0;
}
