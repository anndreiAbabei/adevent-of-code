
namespace AOC2023.Day1;

public static class Program
{
    private static readonly IDictionary<string, int> Numbers = new Dictionary<string, int>
    {
        { "one", 1 },
        { "two", 2 },
        { "three", 3 },
        { "four", 4 },
        { "five", 5 },
        { "six", 6 },
        { "seven", 7 },
        { "eight", 8 },
        { "nine", 9 }
    };
    
    public static void Main(string[] args)
    {
        var lines = File.ReadAllLines(args.Length > 0 ? args[0] : "input.txt");

        var total = lines.Select(CalculateNumber)
                         .DefaultIfEmpty(0)
                         .Sum();

        //55971
        Console.WriteLine($"Result is {total}");
    }
    
    private static int CalculateNumber(string input)
    {
        var numbers = GetAllNumbers(input).ToArray();

        return numbers.Length > 0 
                   ? numbers[0] * 10 + numbers[^1] 
                   : 0;
    }

    private static IEnumerable<int> GetAllNumbers(string input)
    {
        for (var i = 0; i < input.Length; i++)
        {
            var chr = input[i];

            if (char.IsDigit(chr))
                yield return chr - '0';
    
            foreach (var kvp in Numbers)
            {
                if (i + kvp.Key.Length <= input.Length && 
                    input.AsSpan().Slice(i, kvp.Key.Length).Equals(kvp.Key, StringComparison.OrdinalIgnoreCase))
                    yield return kvp.Value;
            }
        }
    }
}
