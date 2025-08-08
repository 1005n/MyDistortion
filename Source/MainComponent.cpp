#include "MainComponent.h"

MainComponent::MainComponent()
{
	addAndMakeVisible(gainSlider);            //guiコンポーネントを表示させるときはこの関数を呼び出さなきゃいけない、「このスライダーを画面に表示させる」という命令
	gainSlider.setRange(1.0,20.0);            //このスライダーの最大・最小を定義
	gainSlider.setValue(5.0);                 //このスライダーが表示されたときの初期値を定義
	gainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow,false,60,20); //ユーザーが自分で好きな数値を入力できるテキストボックスを表示させる
									    //引数１：数字のテキストボックスをスライダーの下に表示
									    //引数２：編集可能にする（trueだと非表示にできる）
									    //引数３：テキストボックスの幅と高さ
	gainSlider.addListener(this);             //gui上のスライダーの値が変わったらSliderValueCahngedが呼び出される
						  //しかしどの関数を呼んでいいか分かりません→監視役としてthis（MainComponent)を登録して！という関数

	//ラベル
	//(表示名,他のオブジェクトにコールバックするかどうか）
	gainLabel.setText("Gain",juce::dontSendNotification);
	//gainラベルをgainスライダーにくっつける設定（gainsliderのアドレス,false→スライダーの上に表示）true→スライダーの左の表示
        gainLabel.attachToComponent(&gainSlider,false);
	//"Gain"の配置位置の設定（今回は真ん中）
	gainLabel.setJustificationType(juce::Justification::centred);



	addAndMakeVisible(toneSlider);
        toneSlider.setRange(500.0,10000.0);
	toneSlider.setValue(5000.0);
	toneSlider.setTextBoxStyle(juce::Slider::TextBoxBelow,false,60,20);
	toneSlider.addListener(this);

	toneLabel.setText("Tone",juce::dontSendNotification);
	toneLabel.attachToComponent(&toneSlider,false);
	toneLabel.setJustificationType(juce::Justification::centred);



	addAndMakeVisible(levelSlider);
	levelSlider.setRange(0.0,1.0);
	levelSlider.setValue(0.8);
	levelSlider.setTextBoxStyle(juce::Slider::TextBoxBelow,false,60,20);
	levelSlider.addListener(this);

	levelLabel.setText("Level",juce::dontSendNotification);
	levelLabel.attachToComponent(&levelSlider,false);
        levelLabel.setJustificationType(juce::Justification::centred);




	setSize(400,200);//ウィンドウサイズ
	setAudioChannels(1,1);  //第一引数（入力）１（マイク）
				//第二引数（出力）１（スピーカー）
}


MainComponent::~MainComponent()
{
	shutdownAudio();
}

//================================================================================================================================================================================


void MainComponent::prepareToPlay(int,double sampleRate)  //音の再生が始まるときに呼ばれる関数
							  //第一引数は「一回の処理でくるサンプル数」今回は使わないので空欄
							  //第二引数は「サンプリングレート」（連続信号を１秒間に何回デジタル化するか）
{
	currentSampleRate = sampleRate;                   //sampleRateはjuceからわたされる「現在のサンプリングレート」、それをcurrentSampleRateに渡しておくと他の関数で使える
	toneFilter.setCoefficients(juce::IIRCoefficients::makeLowPass(sampleRate,tone));
	//ローパスフィルター（低音だけを通すフィルター）を作る関数
	//sampleRateに入るサンプリングレートでtone以上をカットするという意味
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) //オーディオエンジンが「次の音頂戴」っていう関数
											//引数は、const～Info&までが型定義でAudio～Infoとは出力バッファの情報が入っている構造体
											//引数に次に出す音についての情報を書き込んでください、という意味
{
	auto* channelData = bufferToFill.buffer->getWritePointer(0,bufferToFill.startSample); //この関数の目的：書き込み用ポインタを取得し、音データを書き込む
                                                                                        	//bufferToFillポインターがさすメンバ関数get～Pointerを呼び出す
											      //第一引数:処理対象のチャンネル番号
											      //第二引数：バッファの何番目に書き込みはじめるか

	for(int i = 0;i <bufferToFill.numSamples;++i)                     //サンプル単位でループ処理
									  //numsampulesはこのバッファに含まれるサンプル数
	{
          float input = channelData[i]*gain;                              //元々の音にgainをかけて音量を増幅、gainをあげれば歪みが大きくなる

	  //ハードクリッピング処理
	  float clipped = juce::jlimit(-1.0f,1.0f,input);                 //jlimit(max,min,value)は強制的にvalueをmin <= value <= maxとする関数

	  //簡易トーンフィルター（ローパス）
	  float filtered = toneFilter.processSingleSampleRaw(clipped);    //ローパスフィルターで高音を削る
									  //ローパスフィルターを通したclippedをfilteredに入れている

	  //出力レベル調整
	  channelData[i] = filtered*level;                                //最後に音量をlevelで調整
									  //channelDataに書き戻すと、それがスピーカーに出力されます
	}
}


void MainComponent::releaseResources() {}

void MainComponent::paint(juce::Graphics& g)  //juce::Graphicsは２D描画ライブラリのコア
					      //gは描画用のペン・筆の様なオブジェクト
					      //gを通じて四角形・テキストなどを書く
{
	g.fillAll(juce::Colours::black);      //背景を真っ黒に塗る
}

void MainComponent::resized()
{
	auto area = getLocalBounds().reduced(20); //このローカルコンポーネント全体を取得、上下左右２０ピクセルずつ内側につめる
        auto sliderWidth = area.getWidth()/3;     //コンポーネントを三つに分ける

	gainSlider.setBounds(area.removeFromLeft(sliderWidth).reduced(10));//gainスライダーをareaを三分割したsliderWidthの一番左側に配置、上下左右１０ピクセル内側に詰める
	toneSlider.setBounds(area.removeFromLeft(sliderWidth).reduced(10));
	levelSlider.setBounds(area.reduced(10));
}

void MainComponent::sliderValueChanged(juce::Slider* slider) //juceのスライダーが変更されたときに呼ばれるコールバック関数
							     //引数はどのスライダーが変更されたかを表すポインタ
{
	//getValueは現在のスライダーの値を取得する関数
	//まず、Sliderの値が変更されたら自動的にslider～Changedが呼ばれる
	//sliderはどのスライダーが変更されたのかを表すポインタ、&gainSliderはgainSliderのアドレス、つまりこの値が同じならばgainSliderの値が変更されたということ
	if (slider == &gainSlider) gain = gainSlider.getValue();  
	if (slider == &toneSlider) {
		tone = toneSlider.getValue();
		//prepareToPlayのtoneFilterを定義しなおしている
		toneFilter.setCoefficients(juce::IIRCoefficients::makeLowPass(currentSampleRate,tone));
	}
	if (slider == &levelSlider) level = levelSlider.getValue();
}

