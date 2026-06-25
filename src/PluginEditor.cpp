#include "PluginEditor.h"

#include "Branding.h"
#include "ParamIDs.h"
#include "PluginProcessor.h"

namespace drift
{
    using ActivationComponent = moonbase::juce_integration::ActivationComponent;
    using Screen = moonbase::juce_integration::ActivationController::Screen;

    DriftAudioProcessorEditor::DriftAudioProcessorEditor (DriftAudioProcessor& p)
        : juce::AudioProcessorEditor (&p),
          processor_ (p),
          field_ (p.state())
    {
        setLookAndFeel (&lnf_);

        // ── [drift] decoration: the branded knobs / grain field / meters below
        // are pure DRIFT styling and have nothing to do with licensing. The only
        // licensing-relevant code in this editor is the ActivationComponent block
        // further down (marked [moonbase] REQUIRED). ──
        auto& apvts = processor_.state();
        auto attach = [&] (ui::DriftKnob& knob, const char* id)
        {
            addAndMakeVisible (knob);
            sliderAtts_.push_back (std::make_unique<SliderAttachment> (apvts, id, knob.slider()));
        };

        attach (density_,  params::density);
        attach (pitch_,    params::pitch);
        attach (time_,     params::time);
        attach (space_,    params::space);
        attach (mix_,      params::mix);
        attach (modRate_,  params::modRate);
        attach (modDepth_, params::modDepth);

        const auto roundedPct = [] (double v) { return juce::String (juce::roundToInt (v)); };
        density_.setValueFormatter (roundedPct);
        space_.setValueFormatter (roundedPct);
        mix_.setValueFormatter (roundedPct);
        modDepth_.setValueFormatter (roundedPct);
        pitch_.setValueFormatter ([] (double v)
        {
            const int st = juce::roundToInt (v);
            return (st > 0 ? "+" : "") + juce::String (st);
        });
        time_.setValueFormatter ([] (double v) { return juce::String (v, v < 10.0 ? 2 : 1); });
        modRate_.setValueFormatter ([] (double v) { return juce::String (v, 2); });

        freeze_.setClickingTogglesState (true);
        addAndMakeVisible (freeze_);
        freezeAtt_ = std::make_unique<ButtonAttachment> (apvts, params::freeze, freeze_);

        manage_.onClick = [this] { if (activation_ != nullptr) activation_->appear(); };
        addAndMakeVisible (manage_);

        addAndMakeVisible (field_);
        addAndMakeVisible (inMeter_);
        addAndMakeVisible (outMeter_);

        // ── [moonbase] REQUIRED: the module's brandable activation overlay, SHARING
        // the processor's controller (one license, no re-sync). Add it (here as a
        // modal over the editor, added last → painted on top), size it in resized(),
        // and open it from the Manage License button via appear(). ──
        activation_ = std::make_unique<ActivationComponent> (processor_.licensing());
        activation_->onClose = [this] { activation_->dismiss(); };
        activation_->onActivationChanged = [this] (bool active)
        {
            repaint(); // refresh the status dot; the shared controller already updated the gate

            // On first launch, lock behind the modal only if not already licensed;
            // after that the Manage License button drives it.
            if (! initialCheckSettled_
                && activation_->controller().screen() != Screen::Loading)
            {
                initialCheckSettled_ = true;
                if (! active)
                    activation_->appear();
            }
        };
        addChildComponent (*activation_);

        setSize (branding::windowWidth, branding::windowHeight);

        // The processor already start()ed the shared controller, so it may have
        // settled before this editor opened — in which case onActivationChanged
        // (which only fires on future changes) won't. Reflect the current state now;
        // if it's still Loading, onActivationChanged handles it when it settles.
        if (activation_->controller().screen() != Screen::Loading)
        {
            initialCheckSettled_ = true;
            if (! activation_->controller().license().has_value())
                activation_->appear();
        }
    }

    DriftAudioProcessorEditor::~DriftAudioProcessorEditor()
    {
        setLookAndFeel (nullptr);
    }

    void DriftAudioProcessorEditor::paint (juce::Graphics& g)
    {
        using namespace branding;

        paintFieldBackground (g, getLocalBounds());

        // Header lockup.
        auto header = getLocalBounds().removeFromTop (headerHeight).reduced (28, 0);
        auto title = header.removeFromTop (50);
        g.setColour (colours::ice);
        g.setFont (branding::font (fonts::display, 30.0f, juce::Font::bold));
        g.drawText ("DRIFT", title.withTrimmedTop (14), juce::Justification::bottomLeft);
        g.setColour (colours::iceMuted);
        g.setFont (branding::font (fonts::mono, 11.0f, juce::Font::plain));
        // fromUTF8: juce::String's const char* ctor is CharPointer_ASCII, so a raw
        // UTF-8 middle dot would render as "Â·". This decodes it correctly.
        g.drawText (juce::String::fromUTF8 ("GRANULAR CLOUD  \xc2\xb7  CORINO"),
                    header, juce::Justification::topLeft);

        // License status dot to the left of the Manage button.
        juce::String statusText = "Locked";
        juce::Colour dotColour = colours::locked;
        if (activation_ != nullptr)
        {
            const auto& license = activation_->controller().license();
            if (license.has_value())
            {
                dotColour = colours::licensed;
                statusText = license->trial ? "Trial" : "Licensed";
            }
        }

        const auto manageBounds = manage_.getBounds();
        const float dotR = 4.0f;
        const float dotX = (float) manageBounds.getX() - 12.0f - dotR;
        const float dotY = (float) manageBounds.getCentreY();
        g.setColour (dotColour);
        g.fillEllipse (dotX - dotR, dotY - dotR, dotR * 2.0f, dotR * 2.0f);
        g.setColour (colours::iceMuted);
        g.setFont (branding::font (fonts::mono, 10.0f, juce::Font::plain));
        g.drawText (statusText.toUpperCase(),
                    juce::Rectangle<int> (0, manageBounds.getY(), (int) dotX - 16 - 8, manageBounds.getHeight()),
                    juce::Justification::centredRight);

        // Hairlines under the header and above the footer.
        g.setColour (colours::surfaceLine);
        g.fillRect (getLocalBounds().withTrimmedTop (headerHeight).removeFromTop (1).reduced (24, 0));
        g.fillRect (getLocalBounds().removeFromBottom (footerHeight + 1).removeFromTop (1).reduced (24, 0));
    }

    void DriftAudioProcessorEditor::resized()
    {
        using namespace branding;

        if (activation_ != nullptr)
            activation_->setBounds (getLocalBounds());

        manage_.setBounds (getWidth() - 28 - 132, (headerHeight - 32) / 2 + 6, 132, 32);

        auto area = getLocalBounds();
        area.removeFromTop (headerHeight);
        field_.setBounds (area.removeFromTop (fieldHeight));

        // Footer: IN / OUT meters on the right.
        auto footer = area.removeFromBottom (footerHeight).reduced (24, 12);
        auto meters = footer.removeFromRight (180);
        inMeter_.setBounds (meters.removeFromTop (meters.getHeight() / 2));
        outMeter_.setBounds (meters);

        // A 4 x 2 grid of controls fills the middle band: five knobs, the two mod
        // knobs, and the Freeze toggle (a pill in the last cell).
        auto grid = area.reduced (24, 8);
        auto row1 = grid.removeFromTop (grid.getHeight() / 2);
        auto row2 = grid;

        auto layoutRow = [] (juce::Rectangle<int> row,
                             std::initializer_list<juce::Component*> items,
                             juce::Component* pill)
        {
            const int cell = row.getWidth() / (int) items.size();
            for (auto* c : items)
            {
                auto cc = row.removeFromLeft (cell);
                if (c == pill)
                    c->setBounds (cc.withSizeKeepingCentre (juce::jmin (cell - 16, 120), 36));
                else
                    c->setBounds (cc);
            }
        };

        layoutRow (row1, { &density_, &pitch_, &time_, &space_ }, nullptr);
        layoutRow (row2, { &mix_, &modRate_, &modDepth_, &freeze_ }, &freeze_);
    }
}
