#pragma once


namespace GameDev2D
{
	//Forward declaration
	class Timer;

	//Class definition for the TimerCallback interface
	class TimerCallback
	{
	public:
		virtual ~TimerCallback();
		virtual void TimerIsDone(Timer* timer) = 0;
		virtual void TimerDidLoop(Timer* timer) = 0;
	};

	class Timer
	{
	public:
		Timer(double duration, TimerCallback* callBack = nullptr);

		void Update(double delta);

		void Start();
		void Stop();

		void Reset();   //Resets a timer back to zero but doesn't start it
		void Restart(); //Resets AND Starts the timer

		double GetDuration();
		double GetElapsed();
		double GetRemaining();

		float GetPercentageComplete();

		void SetDoesRepeat(bool doesRepeat);
		bool GetDoesRepeat();

		bool IsRunning();
		bool IsDone();

	private:
		double m_Duration;
		double m_Elapsed;
		bool m_IsRunning;
		bool m_DoesRepeat;
		TimerCallback* m_Callback;
	};
}