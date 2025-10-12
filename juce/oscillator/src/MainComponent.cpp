#include "MainComponent.h"

#include <cstdlib>

//==============================================================================
MainComponent::MainComponent()
    : levelSlider(), levelLabel(), keyboardComponent(keyboardState, MidiKeyboardComponent::horizontalKeyboard) {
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

    levelSlider.setRange(0.0, 1.0);
    levelSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 100, 20);
    levelLabel.setText("Noise Level", juce::dontSendNotification);

    addAndMakeVisible(levelSlider);
    addAndMakeVisible(levelLabel);

    addAndMakeVisible(midiInputListLabel);
    midiInputListLabel.setText("MIDI Input:", juce::dontSendNotification);
    midiInputListLabel.attachToComponent(&midiInputList, true);

    auto midiInputs = juce::MidiInput::getAvailableDevices();
    addAndMakeVisible(midiInputList);
    midiInputList.setTextWhenNoChoicesAvailable("No MIDI Inputs Enabled");

    juce::StringArray midiInputNames;
    for (auto input : midiInputs) midiInputNames.add(input.name);

    midiInputList.addItemList(midiInputNames, 1);
    midiInputList.onChange = [this] { setMidiInput(midiInputList.getSelectedItemIndex()); };

    for (auto input : midiInputs) {
        if (deviceManager.isMidiInputDeviceEnabled(input.identifier)) {
            setMidiInput(midiInputs.indexOf(input));
            break;
        }
    }

    if (midiInputList.getSelectedId() == 0) {
        setMidiInput(0);
    }

    addAndMakeVisible(keyboardComponent);
    keyboardComponent.grabKeyboardFocus();

    // Make sure you set the size of the component after
    // you add any child components.
    setSize(800, 600);
}

MainComponent::~MainComponent() {
    // This shuts down the audio device and clears the audio source.
    shutdownAudio();
}

//==============================================================================
void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate) {
    (void)samplesPerBlockExpected;
    // This function will be called when the audio device is started, or when
    // its settings (i.e. sample rate, block size, etc) are changed.

    // You can use this function to initialise any resources you might need,
    // but be careful - it will be called on the audio thread, not the GUI
    // thread.

    // For more details, see the help for AudioProcessor::prepareToPlay()
    sample_rate = static_cast<int>(sampleRate);
    saw.reset(sample_rate, 440.0f);
    square.reset(sample_rate, 440.0f);
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) {
    juce::MidiBuffer incomingMidi;
    midiCollector.removeNextBlockOfMessages(incomingMidi, bufferToFill.numSamples);  // [11]

    // For simplicity, just use the last noteOn event to set the next note
    if (!incomingMidi.isEmpty()) {
        for (const auto& event : incomingMidi) {
            Logger::writeToLog(event.getMessage().getDescription());

            const auto msg = event.getMessage();

            if (msg.isNoteOn()) {
                auto freq = msg.getMidiNoteInHertz(msg.getNoteNumber());
                saw.reset(sample_rate, freq);
                square.reset(sample_rate, freq);
            }
        }
    }

    // Your audio-processing code goes here!
    auto level = static_cast<float>(levelSlider.getValue());

    // For more details, see the help for AudioProcessor::getNextAudioBlock()

    std::vector<float> square_buf(static_cast<size_t>(bufferToFill.numSamples));
    std::vector<float> saw_buf(static_cast<size_t>(bufferToFill.numSamples));

    square.processAudio(square_buf.data(), static_cast<size_t>(bufferToFill.numSamples));
    saw.processAudio(saw_buf.data(), static_cast<size_t>(bufferToFill.numSamples));

    auto buf = bufferToFill.buffer;
    for (int chan = 0; chan < buf->getNumChannels(); chan++) {
        auto ptr = buf->getWritePointer(chan);
        for (size_t i = 0; i < static_cast<size_t>(bufferToFill.numSamples); i++) {
            *ptr = (square_buf[i] * level) + (saw_buf[i] * (1.0f - level));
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

    midiInputList.setBounds(200, 30, getWidth() - 210, 20);
    keyboardComponent.setBounds(10, 60, getWidth() - 20, getHeight() - 70);
}
