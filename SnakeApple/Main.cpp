# include <Siv3D.hpp> // Siv3D v0.6.16

struct IntVec {
	int32 x;
	int32 y;
};

// プレイヤークラス
struct Player
{
	int32 playerX = 0;
	int32 playerY = 0;

	int32 playerDirection = 0;

	Texture texture{ U"😃"_emoji };

	int32 playerLen = 1;

	Array<IntVec> playerLog;

	// プレイヤーの状態を更新する関数
	void update()
	{
		if (KeyLeft.pressed()) {
			playerDirection = 2;
		}
		if (KeyRight.pressed()) {
			playerDirection = 0;
		}
		if (KeyUp.pressed()) {
			playerDirection = 1;
		}
		if (KeyDown.pressed()) {
			playerDirection = 3;
		}

		if (playerDirection == 0) {
			playerX++;
			if (playerX >= 10) {
				playerX = 0;
			}
		}
		if (playerDirection == 2) {
			playerX--;
			if (playerX <= -1) {
				playerX = 9;
			}
		}
		if (playerDirection == 1) {
			playerY--;
			if (playerY <= -1) {
				playerY = 9;
			}
		}
		if (playerDirection == 3) {
			playerY++;
			if (playerY >= 10) {
				playerY = 0;
			}
		}

		//プレイヤーが動いたものを記録
		playerLog.push_front(IntVec{ playerX,playerY });
		if (playerLog.size() > playerLen + 1) {
			playerLog.pop_back();
		}

	}

	// プレイヤーを描く関数
	void draw() const
	{
		texture.scaled(0.3).drawAt(Vec2{ 175 + playerX*50 ,75 + playerY*50 });
	}

	void getApple() {
		playerLen += 1;
	}
};

struct Apple {
	IntVec pos = IntVec{ 0,5 };
	Texture texture{ U"🍎"_emoji };

	void changePos(Player& player) {
		bool flag = false;
		while (!flag) {
			flag = true;
			pos = IntVec{ Random(0,9),Random(0,9) };

			for (const auto& pPos : player.playerLog) {
				if (pPos.x == pos.x && pPos.y == pos.y) {
					flag = false;
				}
			}
		}
	}

	void update(Player& player) {
		if (pos.x == player.playerX && pos.y == player.playerY) {
			changePos(player);
			player.getApple();
		}
	}

	void draw() const
	{
		texture.scaled(0.3).drawAt(Vec2{ 175 + pos.x * 50 ,75 + pos.y * 50 });
	}
};


void Main()
{
	Scene::SetBackground(ColorF{ 0.6, 0.8, 0.7 });

	Player player;

	Apple apple;
	double accumulatedtime = 0.0;

	while (System::Update())
	{
		for (int32 y = 0; y < 10; y++) {
			for (int32 x = 0; x < 10; x++) {
				Rect(152 + x*50, 52 + y*50, 46).draw(Palette::Beige);
			}
		}

		accumulatedtime += Scene::DeltaTime();

		if (accumulatedtime > 0.5) {
			accumulatedtime -= 0.5;
			player.update();
		}

		player.draw();

		apple.update(player);

		apple.draw();

		ClearPrint();
		//デバッグ用
		Print(player.playerLen);
		
	}
}

//
// - Debug ビルド: プログラムの最適化を減らす代わりに、エラーやクラッシュ時に詳細な情報を得られます。
//
// - Release ビルド: 最大限の最適化でビルドします。
//
// - [デバッグ] メニュー → [デバッグの開始] でプログラムを実行すると、[出力] ウィンドウに詳細なログが表示され、エラーの原因を探せます。
//
// - Visual Studio を更新した直後は、プログラムのリビルド（[ビルド]メニュー → [ソリューションのリビルド]）が必要な場合があります。
//
