mrubyをシミュレーションのプログラムに組み込んでDSLとして利用するときmrubybindでコアとmruby関連部分とを疎結合にする
=================================================================================================
2024年に
[mrubyをC言語のシミュレーションのプログラムに組み込んでDSLとして利用する](https://gist.github.com/t-nissie/8b0ebccab3fe41ada28ea0e7fb0b6c23)
という記事をgistに書きました。しかし、例示したプログラムでは物理シミュレーションのコア部分とmruby関連部分とが強く結合しすぎていました。
そこでこのディレクトリではmrubybindを利用してコア部分とmruby関連部分との分離を試みます。
例えばDSLを容易に変更できるくらい弱く結合した実装を目標とします。

mrubybindについては
[C++のクラスやメソッドを半自動的にmrubyに変換(bind)してくれるmrubybindを調査](https://gist.github.com/t-nissie/a2eeabc18c4cd5b010f89890ff30dc5f)
も参照してください。

本gist記事は[mrubyファミリ (組み込み向け軽量Ruby) Advent Calendar 2026](https://qiita.com/advent-calendar/2024/mruby-family)
の2026年12月20日分でもあります。



c++だけで実装
-----------
