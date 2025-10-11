#include "MainComponent.h"

#include <cstdlib>

//==============================================================================
MainComponent::MainComponent() : levelSlider(), levelLabel() {
    // Make sure you set the size of the component after
    // you add any child components.
    setSize(800, 600);

    // Some platforms require permissions to open input channels so request that
    // here
    if (juce::RuntimePermissions::isRequired(juce::RuntimePermissions::recordAudio) &&
        !juce::RuntimePermissions::isGranted(juce::RuntimePermissions::recordAudio)) {
        juce::RuntimePermissions::request(juce::RuntimePermissions::recordAudio,
                                          [&](bool granted) { setAudioChannels(granted ? 2 : 0, 2); });
    } else {
        // Specify the number of input and output channels that we want to open
        setAudioChannels(2, 2);
    }

    levelSlider.setRange(0.0, 0.25);
    levelSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 100, 20);
    levelLabel.setText("Noise Level", juce::dontSendNotification);

    addAndMakeVisible(levelSlider);
    addAndMakeVisible(levelLabel);
}

MainComponent::~MainComponent() {
    // This shuts down the audio device and clears the audio source.
    shutdownAudio();
}

//==============================================================================
void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate) {
    (void)sampleRate;
    (void)samplesPerBlockExpected;
    // This function will be called when the audio device is started, or when
    // its settings (i.e. sample rate, block size, etc) are changed.

    // You can use this function to initialise any resources you might need,
    // but be careful - it will be called on the audio thread, not the GUI
    // thread.

    // For more details, see the help for AudioProcessor::prepareToPlay()
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) {
    // Your audio-processing code goes here!
    auto level = 2.0f * static_cast<float>(levelSlider.getValue()) / static_cast<float>(RAND_MAX);

    // For more details, see the help for AudioProcessor::getNextAudioBlock()

    auto buf = bufferToFill.buffer;
    for (int chan = 0; chan < buf->getNumChannels(); chan++) {
        auto ptr = buf->getWritePointer(chan);
        for (int i = 0; i < buf->getNumSamples(); i++) {
            *ptr = (level * static_cast<float>(rand())) - 1.0f;
            ptr++;
        }
    }
}

void MainComponent::releaseResources() {
    // This will be called when the audio device stops, or when it is being
    // restarted due to a setting change.

    // For more details, see the help for AudioProcessor::releaseResources()
}

//==============================================================================
void MainComponent::paint(juce::Graphics& g) {
    // (Our component is opaque, so we must completely fill the background with
    // a solid colour)
    g.fillAll(getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId));

    // You can add your drawing code here!
}

void MainComponent::resized() {
    // This is called when the MainContentComponent is resized.
    // If you add any child components, this is where you should
    // update their positions.
    levelLabel.setBounds(10, 10, 90, 20);
    levelSlider.setBounds(100, 10, getWidth() - 110, 20);
}
