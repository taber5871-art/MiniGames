using System;
using System.Runtime.InteropServices;

namespace randomutils
{
    
    public class Engine
    {
        public enum Choice
        {
            Paper, // 0
            Rock, // 1
            Scissors // 2
        }

        public enum Result
        {
            Tie, // 0
            Lose, // 1
            Win  // 2
        }

        public enum TTTXO 
        {
            None, // 0
            X, // 1
            O // 2
        }
    }
}