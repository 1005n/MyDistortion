#pragma once

#include <JuceHeader.h>

class MainComponent :public juce::AudioAppComponent,juce::Slider::Listener
{
	public:
		MainComponent();
		~MainComponent() override;

		void prepareToPlay(int samplesPerBlockExpected,double sampleRate) override;
		void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
		void releaseResources() override;

		void paint(juce::Graphics&) override;     //guiの見た目を描画する関数
		void resized() override;

	        void sliderValueChanged(juce::Slider* slider) override;   //juceのスライダーの値が変わった瞬間に実行されるコールバック関数
									  //引数はどのスライダーが動いたかを表すポインタ
									  //コールバック関数とは何かが起きた時に自動的に呼ばれる関数
	private:
	         juce::Slider gainSlider,toneSlider,levelSlider;          //juce::Sliderは型定義、つまりintみたいな感じ。この行では変数宣言しているということ
		 juce::Label  gainLabel,toneLabel,levelLabel;
		 float gain = 1.0f;                                       //juceではfloat型を使うのでこの数字はfloat型ですよ、というのを明示的に示すために1.0fと書いている
	         float tone = 5000.0f; //Hz
		 float level = 1.0f;
		 double currentSampleRate = 44100.0;                      //サンプリングレートは精密な計算が必要なのでdouble型、他はパフォーマンス重視でfloat型にして軽くしている
		 juce::IIRFilter toneFilter;

		 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
	         	 
