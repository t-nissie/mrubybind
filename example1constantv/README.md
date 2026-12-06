mrubyをシミュレーションのプログラムに組み込んでDSLとして利用するときmrubybindでコアとmruby関連部分とを疎結合にする
=================================================================================================
シミュレーション、CAD、画像処理、ゲーム、テキストエディタなどのアプリで
[Tcl](https://wiki.tcl-lang.org/page/embedded),
Scheme ([TinyScheme](https://en.wikipedia.org/wiki/TinyScheme),
[Extension Language Kit](https://en.wikipedia.org/wiki/Extension_Language_Kit), etc),
[Lua](https://en.wikipedia.org/wiki/List_of_applications_using_Lua),
Python, LISPなどが
domain-specific language (DSL) として採用されていて、
パラメーターサーチ、
繰り返し処理、
機能拡張、
シナリオの記述、
カスタマイズ、
自動化など
複雑な処理をしたい時に便利なことがあります。
このフォークしたmrubybindの下に勝手に作った例題subdirectoryでは、
超簡単な等速直線運動をするだけのシミュレーションのC++プログラムを
mrubybindを使ってrubyスクリプトからコントロールできるようにします。
マイコンを使ったハードウェアに「組み込む」のではなく、
PCのプログラムに「組み込む」かんじです。

本例題は[mrubyファミリ (組み込み向け軽量Ruby) Advent Calendar 2026](https://qiita.com/advent-calendar/2026/mruby-family)
の2026年12月20日分でもあります。
2024年に
[mrubyをC言語のシミュレーションのプログラムに組み込んでDSLとして利用する](https://gist.github.com/t-nissie/8b0ebccab3fe41ada28ea0e7fb0b6c23)
という記事をgistに書きました。
しかし、そこで例示したプログラムでは物理シミュレーションのコア部分とmruby関連部分とが強く結合しすぎていました。
そこでこの例題subdirectoryではmrubybindを利用してコア部分とmruby関連部分との分離を試みます。
C++だけで動かしたり、DSLを容易に別言語に変更できるくらい弱く結合した実装を目標とします。
mrubybindについては
[C++のクラスやメソッドを半自動的にmrubyに変換(bind)してくれるmrubybindを調査](https://gist.github.com/t-nissie/a2eeabc18c4cd5b010f89890ff30dc5f)
も参照してください。

この文書の著者の西松は週末に
Fortranで[強誘電体のシミュレーター](http://loto.sourceforge.net/feram/)を書いたりしています。
ユーザさんはわがままで外部電場や外部応力や温度を時間の関数として自由に設定したがります。
そんな時にRubyで自由にシミュレーションをコントロールできたら便利だと思って、
[RuFerr](https://github.com/t-nissie/ruferr/)というプロジェクトを始めたのですが、ぜんぜん進んでいません。


c++だけで実装
-----------
ConstantvCXXクラスを定義して使っている。

    Makefile
    constantv-class.cc
    constantv-class.h
    constantvcxx.cc

